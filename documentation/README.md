# Documentation
This folder contains all the files such as our reports as well as PCB design files and 3D CAD files <br>

### `3D-Printed-Case.stl`
This STL file contains the main enclosure for the CowNect electronics and battery. <br>
The case is designed to protect the PCB and battery while allowing the device to be mounted to a cattle collar (designed to work with a 42mm wide fabric collar) and can be downloaded and printed using any 3D printer. <br>
The original case was printed using PETG because of its durability, impact resistance, and suitability for outdoor use. <br>

### `3D-Printed-Case-Cover.stl`
This STL file contains the removable cover for the CowNect enclosure. <br>
The cover is designed to secure the PCB and battery inside the main case while still allowing the enclosure to be opened for maintenance or hardware changes. <br>

### 'final_report_fall_2026.pdf'
This PDF file contains the final project report for the CowNect group working on this project during the fall semester of 2026. <br>

### `PCB-Schematic.pdf`
This PDF contains the electrical schematic used to design the CowNect printed circuit board, to be made available for future revisions. <br>
The schematic documents the connections between the ESP32-S3 microcontroller, GPS module, LoRa radio, accelerometer, temperature sensors, power circuitry, USB interface, and other supporting components. <br>
The schematic was created using EasyEDA, but the documented circuit can be recreated in Altium Designer, KiCad, Eagle, or another industry-standard PCB design tool. <br>

### `SCSETech-CowNect-Poster.pdf`
This PDF contains the conference poster prepared and presented for the CowNect senior project, and was presented at the SCSETech Conference on December 3, 2026. <br>
The poster summarizes the project's motivation, system design, hardware and software architecture, testing methodology, results, and future improvements. <br>

## Printing and Assembly Notes

- The enclosure and cover were designed for FDM 3D printing. <br>
- PETG was used for the original parts because the collar may be exposed to moisture, dirt, sunlight, mechanical impacts while on a collar that is placed on a cow. <br>
- Additional sealing may need to be done if testing in weather conditions such as rain. In our testing, we had to hot glue the holes in the case that were created for the antenna and thermistor, as it was raining during our available testing window. <br>