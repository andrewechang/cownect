## `firmware-receiver/README.md`

```markdown
# CowNect LoRa Receiver Firmware

This folder contains the firmware for the CowNect LoRa receiver. <br>
The firmware was created for the Heltec WiFi LoRa 32 ESP32-S3 development board. <br>
The receiver listens for LoRa packets from CowNect collars, decodes the packet data, displays status information on the OLED, and sends JSON output to the ground station through USB Serial. <br>

## Instructions
- Create a new ESP-IDF project and place all of the files from the /main folder into the project /main folder <br>
- Use the function "ESP-IDF: Select Device Target" and select ESP32s3 <br>
- Select the correct COM port to use based on your device plugged into your computer <br>
- Build and flash the project <br>
Output (one JSON line per LoRa packet on USB serial, 115200 baud): <br>
- `"type":"telemetry"` - 49-byte summary from the collar in HYBRID mode (averages, GPS, temperatures, flags) <br>
- `"type":"features"` - 157-byte packet (version 2) from the collar in LORA_FULL mode (15 s recording every minute): GPS, temperatures (null when not valid), sound events, `mic_rms` and `accel_x/y/z_derivative` (averages for the database, null when not valid), and per 3 s block the tilt X/Y/Z, movement (odba_mg), biggest jolt (peak_mg), movement bursts (moves), acceleration derivative per axis (jerk_x/y/z_gps, g/s) and sound level in three bands; plus `loudness_db`, one value per second <br>
- `"type":"lora_invalid"` - a packet that is neither <br>

## Hardware

This firmware is intended for a Heltec WiFi LoRa 32 ESP32-S3 development board with the following LoRa connections configured in `main/config.h`: <br>

- Chip select: GPIO 8 <br>
- SPI clock: GPIO 9 <br>
- MOSI: GPIO 10 <br>
- MISO: GPIO 11 <br>
- Reset: GPIO 12 <br>
- BUSY: GPIO 13 <br>
- DIO1: GPIO 14 <br>

The receiver is configured for a 915 MHz LoRa frequency. <br>

## LoRa Configuration

The current radio settings are defined in `main/config.h`: <br>

```text
Frequency: 915 MHz
Bandwidth: 500 kHz
Spreading factor: 10
Coding rate: 4/5
Sync word: 0x1424
Preamble length: 8
SPI frequency: 8 MHz