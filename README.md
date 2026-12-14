# smart-blinds-controller
Open-source ESP8266 + 28BYJ-48 retrofit blinds tilter with Google Home control, EEPROM position memory, and 3D-printed CAD. Finished and successfully deployed V1 build.
## Overview & Motivation
I wanted an easy way to automatically open and close an existing set of drawstring blinds, preferably from my phone. I used existing parts that I had around, so the V1 build definitely isn't ideal - but it's a simple concept that can be improved upon quite easily.
The working V1 uses the following core parts:
- **ESP8266** (Wi-Fi and cloud connectivity)
- **28BYJ-48** stepper motor
- **ULN2003** stepper driver board
I used Sinric to connect the ESP8266 to my Google Home, allowing me fast easy voice control and scheduled commands. The Google Home app allows me to set the blinds to open at sunrise and close at sunset. I personally needed to use a 9V source - I tried a regular 5V source, but couldn't generate enough torque at spots where my drawstring got stuck. Note that the 28BYJ-48 / ULN2003 is nominally a 5V motor/driver setup, so running at 9V is a spare-parts workaround.
## Features
- **Spool & mechanical drive:** Motorized spool with a hollow core axle, allows the drawstrings to be fed in and clamped. Not the easiest for assembly, but works.
- **EEPROM state memory:** Saves its last set position of either open or closed.
- **Compact footprint:** While still bigger than I'd like it to be, the entire assembly is only about 16x5x4cm
- **Flexible Google Home triggers:** Once connected to your Google Home over Sinric (the free plan offers three devices), can be activated by any number of methods (voice control, scheduled triggers, location-based triggers)
## Hardware & Bill of Materials (BOM)
- **1x ESP8266 NodeMCU** – Wi-Fi microcontroller, connecting to Sinric Pro, EEPROM state logic, handles motor driver
- **1x 28BYJ-48 Stepper Motor** – Geared stepper motor
- **1x ULN2003 Driver Board** – Stepper motor driver interface
- **1x 9V Power Supply** – Wall adapter for extra torque margin *(note: the 28BYJ-48 and ULN2003 are nominally 5V parts)*
- **4x 6701-2RS Deep Groove Ball Bearings** – Z2, 12mm × 18mm × 4mm
- **1x 110mm GT-2 Timing Belt 6mm Width 2mm Pitch** – For connecting the motor output gear to the spool gear
- **3D-Printed Parts** – Hollow-core spool, frame, cover, spacers, and mounting bracket (files in `/cad`)
- **Misc. Hardware** – Dupont wires, M3 heat inserts, M3 screws, and mounting fasteners to attach to your wall
## Wiring & Pinout
### ESP8266 NodeMCU to ULN2003 Driver
- **D1 (GPIO 5)** → **IN1**
- **D2 (GPIO 4)** → **IN2**
- **D3 (GPIO 0)** → **IN3**
- **D4 (GPIO 2)** → **IN4**
### Power & Ground
- **9V Positive (+):** Connect to both the ULN2003 **`+` (5V–12V)** pin (with the jumper cap installed) and the ESP8266 **`VIN`** pin.
- **9V Negative (-):** Connect to both the ULN2003 **`-` (`GND`)** pin and the ESP8266 **`GND`** pin.
## Mechanical Design & CAD
All CAD files are in `/cad`. The main assembly file reflects the final V1 build, with unused parts hidden in the model tree rather than deleted. I initially had all spacers printed, but I ended up only needing to use two of them, as the cover secures together the entire assembly once mounted to the wall. It also makes assembly much, much easier to not use the hidden spacers. I printed all parts in PLA.
## Firmware, Assembly, Setup
### Firmware
1. Open `/firmware/blinds1.ino` in the **Arduino IDE** (targeting your **ESP8266 NodeMCU** board).
2. Install the required libraries via the Arduino IDE **Library Manager** (e.g., `AccelStepper`, `SinricPro`, and `EEPROM`).
3. Update your Wi-Fi and Sinric Pro credentials in the sketch before uploading.
4. Flash the firmware to the ESP8266 over USB.
### Assembly

### Setup

## Design Iterations, Lessons Learned, V2 Roadmap
