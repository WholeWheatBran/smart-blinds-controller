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
Note that the blinds **cannot be used manually** after this is installed. This opener, as built, also takes about a minute to either open or close.
## Hardware & Bill of Materials (BOM)
- **1x ESP8266 NodeMCU** – Wi-Fi microcontroller handling Sinric Pro connectivity, EEPROM state logic, and stepper driver control
- **1x 28BYJ-48 Stepper Motor** – Geared stepper motor
- **1x ULN2003 Driver Board** – Stepper motor driver interface
- **1x 9V Power Supply** – Wall adapter for extra torque margin *(note: the 28BYJ-48 and ULN2003 are nominally 5V parts)*
- **4x 6701-2RS Deep Groove Ball Bearings** – Z2, 12mm × 18mm × 4mm
- **1x 110mm GT-2 Timing Belt (6mm width, 2mm pitch)** – Connects the motor drive gear to the spool gear
- **3D-Printed Parts (PLA)** – Custom frame, cover, spacers, gears, and hollow-core spool components (files in `/cad`)
- **Misc. Hardware** – Dupont wires, M3 heat inserts, M3 screws, and wall-mounting fasteners
### Exact 3D-Printed Parts Used (V1 Assembly)
- **1x** `Casing > MiddleFrame`
- **1x** `Casing > BackFrame`
- **1x** `Casing > FrontFrame`
- **1x** `Casing > Extension`
- **2x** `Casing > ShortShortSpacer` *(note: `ShortSpacer`, `LongSpacer`, and `ShortLongSpacer` were excluded from the final V1 build - see Mechanical Design & CAD below)*
- **1x** `Cover`
- **1x** `DriveGear`
- **1x** `Spool > SpoolGear`
- **1x** `Spool > SpoolDivider`
- **4x** `Spool > SpoolEnd`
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
All CAD files are located in `/cad` and were printed in **PLA**. The main assembly file reflects the final V1 mechanical build (excluding the GT-2 belt and electronics boards), with unused parts hidden in the model tree rather than deleted.
- **Spacer Reduction:** While additional spacer variants (`ShortSpacer`, `LongSpacer`, and `ShortLongSpacer`) were originally modeled and printed, only **two** `ShortShortSpacer` parts are required in the final assembly.
- **Cover Retention & Ease of Assembly:** Once mounted to the wall, the outer `Cover` secures the entire assembly together—eliminating the need for the hidden spacers and making physical assembly much easier.
## Firmware, Assembly, Setup, Tips
### Firmware
1. Open `/firmware/blinds1.ino` in the **Arduino IDE** (targeting your **ESP8266 NodeMCU** board).
2. Install the required libraries via the Arduino IDE **Library Manager** (e.g., `AccelStepper`, `SinricPro`, and `EEPROM`).
3. Update your Wi-Fi and Sinric Pro credentials in the sketch before uploading.
4. Flash the firmware to the ESP8266 over USB.
### Assembly & Setup
1. Begin by adding three bearings to the back and middle frame pieces. Add heat inserts to the four corner holes of the back frame (the screws will enter from the same side as the bearing).
   <img width="736" height="543" alt="image" src="https://github.com/user-attachments/assets/ba79f6db-5b3f-41a9-a56e-be02f4740f66" />
2. Next, mount the stepper motor onto the middle frame with the wires leading _away_ from the end with the bearing. The DriveGear can now be snugly slid onto the motor axle. Use two screws (I believe I used M3 coarse thread) to attach the stepper motor to the middle frame
   <img width="704" height="774" alt="image" src="https://github.com/user-attachments/assets/ff7690d3-b948-494f-9787-d78754c261e9" />
3. On the other end of the middle frame, slide in the SpoolGear component as depicted. It should rotate freely within the bearing
   <img width="717" height="673" alt="image" src="https://github.com/user-attachments/assets/1567cf20-a110-4f61-9af4-ba31a5c49329" />
4. Slide the timing belt onto the gears (it should be a snug fit). Slide the back frame onto the assembly as depicted to lock the gears in place
   <img width="890" height="558" alt="image" src="https://github.com/user-attachments/assets/b58a2a20-788c-42a1-9bc6-c5ebb0d3c389" />
5. At this point I added on the extension for PCB housing (with two of the short short spacers) and used two M3 fine thread screws to attach it all together. I would recommend M3x16. There are pegs for mounting the ESP8266 if yours has them - otherwise, I used 3M tape. There are also screwholes for attaching the ULN driver to the interior side of the enclosure.
   <img width="804" height="689" alt="image" src="https://github.com/user-attachments/assets/de060ffe-835f-4228-ae95-b893cd35bfc4" />
   Showing how the enclosure and spacers fit
   <img width="911" height="749" alt="image" src="https://github.com/user-attachments/assets/2cab106d-3288-4ae5-b54a-c30b16067385" />
   Screwholes for ULN driver. Wires from the stepper motor can be quite easily fed through the hole between the gearbox and the electronics enclosure sides.
6. Wire everything together properly per the wiring section above. While not advised by our AI overlords, I was able to do a test run (without any real load) using a 5V USB source. Sinric offers good instructions on how to set up the key and trigger. This is required before the next step to make sure you can easily trigger the system from your phone. Also make sure to wire some type of connector or cable for your 9V source. I ended up wiring in a long cable with 22AWG wires, and splicing it into the Dupont cables for my VIN/GND of the ESP8266 and my + and - of the ULN driver. You may want to do a test with your 9V source to make sure everything is wired correctly.
7. Hold the opener at the top left corner of the window, with the gearbox side down and the electronics side up. The image for this step has a red circle for where the drawstring is clamped into the spool axle. Pull the blinds all the way in one direction (all the way closed), then slide the **opposing** string (ready to be pulled) into the axle. Slide on one SpoolEnd, then slide on the SpoolDivider. It should be a snug friction fit. Slide on another SpoolEnd if it isn't.
   <img width="765" height="821" alt="image" src="https://github.com/user-attachments/assets/05ff8bfb-d2d0-4172-95a0-6f2bdb60089c" />
8. Run the opener to open the blinds while assisting it by pulling the string, as it likely won't have enough strength with just 5V. This is where you may need to tweak the `fullSteps` variable in the `blinds1.ino` firmware to match your window. Mine was perfect at 30000 steps to get from closed tilted downward to level midway open. Note that the programming port can't be accessed once the cover is on (another feature I wish to change in the next version), so be sure to get this right before proceeding.
9. Add the second SpoolEnd past the SpoolDivider, if not already done in Step 7. Slide in the next drawstring (should be where the red circle is), and slide on two more SpoolEnds.
    <img width="1152" height="816" alt="image" src="https://github.com/user-attachments/assets/ea56745d-7074-4094-8b7f-3ab51576601e" />
10. Run the opener to close the blinds, again assisting it. If it's a little bit off, don't worry - the strings can be adjusted slightly after mounting so that it pulls the blinds closed more or less (and thus open less or more). Just ensure the number of motor revolutions is adequate.
11. This is where my execution deviated from my planned assembly. I had designed the assembly to screw together - for both a long M3 screw to be down the center of the spool axle and lock everything in place, and for screws to hold the frames together at the four corner holes. However, I found that simply sliding on the front frame (with a bearing) and the cover was more than enough to hold everything together. Note that the cover has slots for drawstrings in and out, and a small slot for the 9V power cable.
    <img width="1019" height="463" alt="image" src="https://github.com/user-attachments/assets/03d71c06-413f-482f-be43-532913fe9936" />
    Showing the front frame with bearing slid onto the axle
    <img width="642" height="577" alt="image" src="https://github.com/user-attachments/assets/21a4fd86-830c-46bf-a282-e9ab00e51948" />
    Arrows indicate drawstrings in and drawstrings out
12. I ended up mounting with only the two left screwholes, since my window had metal studs and I couldn't get screws through the wall on the right screwholes. As the force is exerted almost completely perpendicular to the screws, I don't believe there's any risk of them pulling out, as long as you get two in.
### Adjustment and Tips
I found a couple of things good to know:
- If the ends of the drawstrings are not heavy, add fishing weights inside them with some tape. No one will tell the difference, and it'll keep the drawstring from looping over itself during spooling.
- If the drawstrings themselves aren't long enough (I had this problem), check the knots within the drawstring ends. Chances are they can be lengthened a bit.
- If the blinds aren't closing tightly, open the blinds with the opener, then pull some of the unspooled drawstring up (so that there's slack between the opener and the start of the drawstring. Maintain this slack as you close the blinds with the opener. Once the blinds are closed, pull the other drawstring through tightly. The blinds should close more fully.
## Design Iterations, Lessons Learned, V2 Roadmap
### Early Iterations: Inverted Timing Belt Gripping
Before arriving at the current spool-and-gearbox architecture, I went through three prototypes of an inverted belt mechanism designed to pinch and pull the drawstring directly with the belt teeth. While clean on paper, it failed in physical testing for a few reasons:
- **Cord compression & inconsistency:** Drawstring thickness varied along its length and compressed under pinch pressure, making grip unreliable.
- **Slipping & jamming:** The cord repeatedly slipped free of the belt teeth or bunched up inside the housing.
Switching to a **hollow-core dual-spool mechanism** solved the slip issue completely by mechanically clamping the opposing drawstrings onto separate winding sections divided by `SpoolDivider`.
### Key Lessons Learned (V1 Build)
- **Over-engineered fastening vs. real-world assembly:** I initially designed the frame stack with four corner heat-set screws, multiple spacer lengths (`ShortSpacer`, `LongSpacer`, `ShortLongSpacer`), and a long axial M3 screw running through the spool core. In practice, sliding on `FrontFrame` and snapping/fitting the outer `Cover` retained the entire assembly cleanly—making installation and string calibration dramatically faster.
- **Gravity & cord tension matter:** Unweighted drawstrings tend to slacken and loop over themselves on the spool. Adding small weights inside the drawstring ends keeps consistent downward tension during winding.
- **Torque margin & wall mounting realities:** Driving a nominally 5V `28BYJ-48` at **9V** provided the extra torque needed to get past sticky spots in the blinds mechanism without stalling. Additionally, hitting metal wall studs meant only the two left mounting holes could be fastened—which held up fine since the drawstring pull acts nearly perpendicular (in shear) to the wall screws.
- **Serviceability after installation:** Having to remove the cover to tweak `fullSteps` over USB reinforced the need for external port access and runtime calibration.
## V2 Roadmap
- **Smaller, slimmer footprint:** Reduce overall dimensions below V1's `16 × 5 × 4 cm` profile by tightening internal clearances and moving away from bulky jumper wires/breakout boards.
- **Faster actuation:** Upgrade the motor/drivetrain so a full open or close cycle takes seconds rather than ~1 minute.
- **More rigid frame retention:** Redesign the frame and cover joints so the housing locks together firmly without relying solely on cover friction or excess fasteners.
- **External USB / programming port access:** Add a cutout in the cover aligned with the microcontroller's USB port so firmware updates don't require disassembly.
- **On-the-fly travel calibration:** Replace hardcoded `fullSteps` recompilation with either a physical adjustment dial/potentiometer or a cloud/Sinric Pro command to tune open/close rotation counts _after_ mounting.
