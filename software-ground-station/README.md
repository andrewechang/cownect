# CowNect Ground Station Software

This folder contains the software that runs on the ground station computer, such as a Jetson Nano or Raspberry Pi. <br>
The ground station receives decoded LoRa data from the Heltec receiver through USB Serial and forwards valid sensor readings to the CowNect FastAPI backend hosted on Render. <br>

## Files

### `serial_test.py`

`serial_test.py` is a simple serial-monitoring script used to verify that the Heltec receiver is successfully sending data to the ground station. <br>
It prints every line received from the receiver, including JSON telemetry packets and ESP32 debugging messages. <br>
This script is useful for testing the USB connection, serial port, and baud rate before running the complete bridge. <br>

### `cownect_bridge.py`

`cownect_bridge.py` performs the main ground-station communication tasks: <br>

- Opens the USB Serial connection to the Heltec receiver. <br>
- Reads incoming lines from the receiver at 115200 baud. <br>
- Ignores ESP-IDF debugging messages that are not valid JSON. <br>
- Accepts `telemetry` and `features` packets. <br>
- Converts the decoded packet into the database format expected by the backend. <br>
- Saves complete `features` packets locally in `features_log.jsonl`. <br>
- Sends readings to the FastAPI backend using an HTTP POST request. <br>
- Continues running if an individual packet or HTTP request fails. <br>

## Requirements

Install the Python dependencies with:

```bash
python -m pip install pyserial requests python-dotenv