// wifi_upload.h - connect to Wi-Fi and send the raw capture to the ground-station
// server over plain TCP.
//
// The collar opens a TCP connection to SERVER_IP:SERVER_PORT, sends a 21-byte upload
// header + the capture stream (data_format.h), then closes. The server must read until
// the collar closes, then close too: the collar waits for that before switching Wi-Fi off.
// Used only when COMM_MODE = COMM_HYBRID (config.h).
#pragma once
#include <stdbool.h>
#include "config.h"
#include "capture.h"

// ================================================================ SETTINGS
#define WIFI_SSID              ""      // network name (2.4 GHz)
#define WIFI_PASSWORD          ""      // network password - do NOT push the real password to GitHub
#define WIFI_CONNECT_TIMEOUT_MS 10000  // wait this long for an IP address from the router
#define TCP_SEND_TIMEOUT_MS    10000   // a send may stall this long

#define SERVER_IP              ""      // ground-station server, e.g. "192.168.1.50" (numbers only)
#define SERVER_PORT            0       // TCP port the server listens on (tools/wifi_receiver.py default: 5000)
// ================================================================

// Returns true when every setting above is filled in;
// otherwise logs the first missing one and returns false.
bool wifi_config_ready(void);

// Starts Wi-Fi, waits for an IP address, sends [upload header][capture stream]
// to the server, then disconnects and turns Wi-Fi off.
// Returns true if every byte was delivered.
bool wifi_upload_capture(const capture_t *c);

// Connection check (used by the subtest project): connects to Wi-Fi, logs the IP
// address and signal strength, opens and closes a TCP connection to the server without
// sending data, then turns Wi-Fi off. Returns true if both steps worked.
// Call wifi_config_ready() first.
bool wifi_test_connection(void);
