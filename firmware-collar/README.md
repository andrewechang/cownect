# CowNect Collar Firmware

Created for ESP32-S3 using ESP-IDF v5.5.5; a different version may cause some parts of the code not to work. <br>

## Folders
| Folder | What it is |
|---|---|
| `main/` | The collar firmware: normal operation only |
| `subtest/` | A separate ESP-IDF project with the hardware bring-up tests, one module at a time. It builds the same driver files from `main/`. |
| `tools/` | PC scripts for the Wi-Fi upload (`COMM_HYBRID`): `wifi_receiver.py` (ground-station server) and `decode.py` |

## What it does
Every `CYCLE_MS` (2 min): sensor power on → record all sensors for `CAPTURE_MS` (15 s) → check the data
and make a summary → send → sensor power off → deep sleep.

- `COMM_LORA_FULL` (default): LoRa only. The collar works out values from the recording
  (`features.c`: per `FEATURE_BLOCK_MS` (3 s) block tilt, movement (ODBA), biggest jolt, movement bursts,
  jerk X/Y/Z and sound in 3 bands; loudness per second, loud sound events, GPS, temperatures) and sends
  them in ONE packet (157 bytes for 15 s, ~0.4 s on air). No raw data is sent.
  Awake ~19.4 s per cycle (15 s recording + ~0.9 s calculation + send), asleep the rest.
- `COMM_HYBRID`: 49-byte summary over LoRa + the full raw recording over Wi-Fi (TCP) to the
  ground-station server (`SERVER_IP`, `SERVER_PORT` in `wifi_upload.h`).

## Settings
| Setting | File | Notes |
|---|---|---|
| `CYCLE_MS`, `CAPTURE_MS` | `main/config.h` | cycle length and recording length |
| `FEATURE_BLOCK_MS` | `main/features.h` | block length. `CAPTURE_MS` should be a multiple of it. At most 9 blocks and 30 s per recording (one LoRa packet); a larger setting does not compile. |
| `COMM_MODE` | `main/config.h` | `COMM_LORA_FULL` or `COMM_HYBRID` |
| `DEVICE_ID` | `main/config.h` | one number per collar |
| `DEBUG_NO_DEEP_SLEEP` | `main/config.h` | 1 = stay awake so the USB monitor stays connected |
| LoRa radio | `main/lora.h` | 915 MHz, SF10, 500 kHz, 22 dBm; must match the receiver |
| Wi-Fi | `main/wifi_upload.h` | SSID, password, server IP and port (`COMM_HYBRID` only) |

The cycle must be longer than the time the collar is awake (about `CAPTURE_MS` + 4.5 s);
otherwise the log shows `OVERRUN` and the next cycle starts at once.

## Build and flash
Collar firmware:
```
idf.py set-target esp32s3      (first time only)
idf.py build
idf.py -p COMx flash monitor
```
Bring-up tests: the same commands inside `subtest/`, with `TEST_NUMBER` set in `subtest/main/subtest.h`.

Settings left empty in `lora.h` and `wifi_upload.h` are skipped with a log message.
PROG switch LOW = idle (safe to flash), HIGH = run.

## Files in `main/`
| File | What it does | Settings at the top |
|---|---|---|
| `config.h` | Board-wide settings and pins | device ID, cycle/capture time, GPS first-fix wait, send mode |
| `main.c` | The cycle, GPS first-fix wait, PROG switch, deep sleep | |
| `capture.c/.h` | Records all sensors together; problem flags; summary | |
| `accel.c/.h` | LIS2DW12 accelerometer, keeps its data in `accel_data_t` | rate, range, read interval |
| `gps.c/.h` | GPS module over UART, standard NMEA (RMC + GGA), keeps its data in `gps_data_t`. Pins: RX = GPIO39, TX = GPIO40 (`config.h`) | UART port, baud |
| `analog.c/.h` | Microphone + both temperatures on the ADC, data in `analog_data_t` | mic rate, temp interval, clip limits, sensor constants |
| `features.c/.h` | Values for the `COMM_LORA_FULL` packet | block length, sound bands, movement / sound-event thresholds |
| `data_format.c/.h` | Telemetry packet, feature packet, raw data stream, upload header | |
| `lora.c/.h` | SX1262 radio (Ra-01SH): sends packets | RF settings |
| `wifi_upload.c/.h` | Wi-Fi + TCP upload to the ground-station server | SSID, password, server IP/port, timeouts |

## Bring-up tests (`subtest/`)
| Test | Module | What it checks |
|---|---|---|
| 1 | ESP32 chip | chip model, flash, PSRAM, memory, reset reason, MAC |
| 2 | Power + switch | sensor rail on/off (measure it), PROG switch level |
| 3 | Accelerometer | chip ID, X/Y/Z in g, \|a\| ≈ 1.0 g lying still |
| 4 | Microphone | sample count, min/max/RMS (RMS rises when you clap) |
| 5 | Temperatures | board + cow probe, raw / mV / ohm / °C every second |
| 6 | GPS | line check of both pins, baud search, every NMEA sentence + parsed position |
| 7 | LoRa SPI | wiring check (sync word register = 0x1424), no transmission |
| 8 | LoRa transmit | sends one 49-byte telemetry packet |
| 9 | Wi-Fi | connects, shows IP + signal, opens a TCP connection to the server |

`TEST_NUMBER` = 1..9 repeats one test; `TEST_ALL` runs all of them once and prints a PASS/FAIL list.

## Serial log after each capture
```
I (..) capture: capture 3 done in 15000 ms
I (..) capture:   accel: 750 samples (expected ~750), FIFO overruns 0
I (..) capture:   gps:   15 fixes, 14 valid, bad sentences 0
I (..) capture:   mic:   480000 samples (expected ~480000), ADC overflows 0, clipped 0 (0.000%)
I (..) capture:   temps: board 15 values, cow 15 values (15 valid)
```
(Example of what to expect, not a real measurement.)
