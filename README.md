# CowNect: Smart IoT Collar for Cattle Health and Location Monitoring

<p align="center">
  <img src="documentation/collars-on-cows.jpg" alt="CowNect collars mounted on cattle" width="750">
</p>

<p align="center">
  Two collars mounted on cattle during testing at the Cattle Unit, courtesy of the Animal and Veterinary Sciences Department at California State Polytechnica University, Pomona.
</p>

## Project Overview

CowNect is an engineering senior design project developed by students in the Electrical & Computer Engineering Department at California State Polytechnic University, Pomona. <br>
The system is designed to collect sensor data from cattle collars and transmit that information to a remote monitoring dashboard. <br>
The collected data includes GPS location, cow temperature, circuit-board temperature, motion, and acceleration features. <br>

This repository represents the sixth iteration of the CowNect senior project. <br>

## Primary Improvements in This Iteration

The main improvements implemented during this sixth project iteration include: <br>

- LoRa communication for improved wireless range between the cattle collar and receiver. <br>
- Heltec ESP32-S3 LoRa receiver capable of receiving data from multiple collars. <br>
- A ground-station bridge that receives data over USB Serial and forwards it to the cloud backend. <br>
- A FastAPI backend deployed on Render. <br>
- PostgreSQL storage for sensor readings and decoded telemetry. <br>
- A React frontend dashboard with an interactive map. <br>

## System Architecture

```text
CowNect Collar
  ├── GPS
  ├── Temperature Sensors
  ├── Accelerometer
  └── LoRa Transmitter
          ↓
Heltec LoRa Receiver
          ↓ USB Serial
Ground Station
          ↓ HTTP
FastAPI Backend
          ↓
PostgreSQL Database
          ↓
React Web Dashboard
```

## Academic Institution
California State Polytechnic University, Pomona <br>
Electrical & Computer Engineering Department <br>
3801 W. Temple Ave. <br>
Pomona, CA 91768 <br>

## Contributors
Advisor: Dr. Tamer Omar <br>
Research Assistant: Sergio Maciel <br>

Team Members: <br>
Andrew Chang <br>
Peter Lin <br>