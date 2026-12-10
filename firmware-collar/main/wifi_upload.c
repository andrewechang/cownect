// wifi_upload.c - Wi-Fi station + one TCP upload per capture to the ground-station server.
#include "wifi_upload.h"
#include <stdlib.h>
#include <string.h>
#include "config.h"
#include "capture.h"
#include "data_format.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "lwip/sockets.h"
#include "nvs_flash.h"

static const char *TAG = "wifi";

#define GOT_IP_BIT BIT0
static EventGroupHandle_t s_events;
static bool s_initialized;

// Checks SSID, server address and both timeouts (see wifi_upload.h).
bool wifi_config_ready(void)
{
    const char *missing = NULL;
    if (strlen(WIFI_SSID) == 0) missing = "WIFI_SSID";
    else if (strlen(SERVER_IP) == 0) missing = "SERVER_IP";
    else if (SERVER_PORT == 0) missing = "SERVER_PORT";
    else if (WIFI_CONNECT_TIMEOUT_MS == 0) missing = "WIFI_CONNECT_TIMEOUT_MS";
    else if (TCP_SEND_TIMEOUT_MS == 0) missing = "TCP_SEND_TIMEOUT_MS";
    if (missing) {
        ESP_LOGW(TAG, "Wi-Fi upload skipped: %s is not set in wifi_upload.h", missing);
        return false;
    }
    return true;
}

// Wi-Fi/IP event handler: when the router gives us an IP address, set GOT_IP_BIT
// so wifi_upload_capture() can stop waiting.
static void on_event(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) xEventGroupSetBits(s_events, GOT_IP_BIT);
}

// One-time Wi-Fi set-up after boot: NVS flash (Wi-Fi needs it), network
// interface, event loop, Wi-Fi driver in station mode with SSID/password.
static bool wifi_init_once(void)
{
    if (s_initialized) return true;
    esp_err_t err = nvs_flash_init();                  // Wi-Fi stores calibration data in NVS
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        err = nvs_flash_init();
    }
    if (err != ESP_OK) return false;
    esp_netif_init();
    esp_event_loop_create_default();
    esp_netif_create_default_wifi_sta();
    wifi_init_config_t init = WIFI_INIT_CONFIG_DEFAULT();
    if (esp_wifi_init(&init) != ESP_OK) return false;
    esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, on_event, NULL);
    s_events = xEventGroupCreate();

    wifi_config_t cfg = {0};
    strncpy((char *)cfg.sta.ssid, WIFI_SSID, sizeof(cfg.sta.ssid));
    strncpy((char *)cfg.sta.password, WIFI_PASSWORD, sizeof(cfg.sta.password));
    esp_wifi_set_mode(WIFI_MODE_STA);
    esp_wifi_set_config(WIFI_IF_STA, &cfg);
    s_initialized = true;
    return true;
}

// Bytes in one upload: the 21-byte upload header + the capture stream (incl. its tail).
static uint32_t upload_size(const capture_t *c)
{
    return UPLOAD_HEADER_BYTES + stream_size(c);
}

// Keeps calling send() on the socket until all len bytes are out.
static bool tcp_write(int sock, const void *data, size_t len)
{
    const uint8_t *p = data;
    while (len > 0) {
        int n = send(sock, p, len, 0);
        if (n <= 0) return false;
        p += n;
        len -= (size_t)n;
    }
    return true;
}

// Sends the upload in order: the 21-byte upload header, the stream head, the
// microphone samples straight from PSRAM, and the 12-byte tail.
static bool write_capture(const capture_t *c, int sock)
{
    uint8_t *head = malloc(STREAM_HEAD_MAX);
    if (!head) {
        ESP_LOGE(TAG, "no memory for the stream head");
        return false;
    }
    uint8_t hdr[UPLOAD_HEADER_BYTES], tail[STREAM_TAIL_BYTES];
    size_t hdr_len = build_upload_header(c, stream_size(c), hdr);
    size_t head_len = build_stream_head(c, head);
    size_t tail_len = build_stream_tail(tail);
    // The ESP32 is little-endian, so the uint16 microphone buffer already has the
    // byte order of the stream format and can be sent as it is.
    bool ok = tcp_write(sock, hdr, hdr_len) && tcp_write(sock, head, head_len) &&
              tcp_write(sock, c->analog.mic, c->analog.mic_count * sizeof(uint16_t)) &&
              tcp_write(sock, tail, tail_len);
    free(head);
    return ok;
}

// Opens a TCP connection to SERVER_IP:SERVER_PORT with the send timeout set.
// Returns the socket, or -1 (and logs) if the server does not accept the connection.
static int open_server_socket(void)
{
    int sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock < 0) return -1;
    struct timeval tv = { .tv_sec = TCP_SEND_TIMEOUT_MS / 1000, .tv_usec = (TCP_SEND_TIMEOUT_MS % 1000) * 1000 };
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));

    struct sockaddr_in addr = { .sin_family = AF_INET, .sin_port = htons(SERVER_PORT) };
    inet_pton(AF_INET, SERVER_IP, &addr.sin_addr);
    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
        ESP_LOGE(TAG, "cannot connect to %s:%d", SERVER_IP, SERVER_PORT);
        close(sock);
        return -1;
    }
    return sock;
}

// send() only hands the bytes to the TCP stack; switching Wi-Fi off right after it
// drops whatever is still in flight (the end of the upload). So: half-close (FIN after
// the last byte), then wait until the server closes its side, which it does only after
// reading everything. True = delivered; false = timeout or error.
static bool wait_until_delivered(int sock)
{
    shutdown(sock, SHUT_WR);
    struct timeval tv = { .tv_sec = TCP_SEND_TIMEOUT_MS / 1000, .tv_usec = (TCP_SEND_TIMEOUT_MS % 1000) * 1000 };
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
    char buf[16];
    int n;
    while ((n = recv(sock, buf, sizeof(buf), 0)) > 0) {}   // the server sends nothing; just wait
    return n == 0;
}

// Opens a TCP connection to the server, sends the upload, waits until it has all
// arrived and closes the connection.
static bool send_to_server(const capture_t *c)
{
    int sock = open_server_socket();
    if (sock < 0) return false;
    bool ok = write_capture(c, sock);
    if (ok && !wait_until_delivered(sock)) {
        ESP_LOGE(TAG, "the server did not confirm the end of the upload (connection lost?)");
        ok = false;
    }
    if (ok) ESP_LOGI(TAG, "uploaded capture %u to the server: %u bytes", (unsigned)c->capture_id,
                     (unsigned)upload_size(c));
    else ESP_LOGE(TAG, "upload interrupted");
    close(sock);
    return ok;
}

// ---------------------------------------------------------------- Wi-Fi
// Init (first time) -> start + connect -> wait up to WIFI_CONNECT_TIMEOUT_MS for
// an IP address. Returns true once the router has given us an IP address.
static bool wifi_connect(void)
{
    if (!wifi_init_once()) {
        ESP_LOGE(TAG, "Wi-Fi init failed");
        return false;
    }
    xEventGroupClearBits(s_events, GOT_IP_BIT);
    esp_wifi_start();
    esp_wifi_connect();
    EventBits_t bits = xEventGroupWaitBits(s_events, GOT_IP_BIT, pdFALSE, pdTRUE,
                                           pdMS_TO_TICKS(WIFI_CONNECT_TIMEOUT_MS));
    if (bits & GOT_IP_BIT) return true;
    ESP_LOGE(TAG, "could not connect to \"%s\" in time", WIFI_SSID);
    return false;
}

// Disconnects and switches the Wi-Fi radio off (safe to call if it never started).
static void wifi_off(void)
{
    esp_wifi_disconnect();
    esp_wifi_stop();
}

// See wifi_upload.h: wifi_connect() -> send to the server -> wifi_off().
bool wifi_upload_capture(const capture_t *c)
{
    if (!wifi_config_ready()) return false;
    bool ok = wifi_connect() && send_to_server(c);
    wifi_off();
    return ok;
}

// See wifi_upload.h: wifi_connect() -> log IP and signal -> open and close a TCP
// connection to the server without sending anything -> wifi_off().
bool wifi_test_connection(void)
{
    bool ok = false;
    if (wifi_connect()) {
        esp_netif_ip_info_t ip = {0};
        esp_netif_get_ip_info(esp_netif_get_handle_from_ifkey("WIFI_STA_DEF"), &ip);
        wifi_ap_record_t ap = {0};
        esp_wifi_sta_get_ap_info(&ap);
        ESP_LOGI(TAG, "connected to \"%s\": IP " IPSTR ", signal %d dBm, channel %d",
                 WIFI_SSID, IP2STR(&ip.ip), ap.rssi, ap.primary);
        int sock = open_server_socket();
        if (sock >= 0) {
            ESP_LOGI(TAG, "server %s:%d accepted the TCP connection (nothing sent)", SERVER_IP, SERVER_PORT);
            close(sock);
            ok = true;
        }
    }
    wifi_off();
    return ok;
}
