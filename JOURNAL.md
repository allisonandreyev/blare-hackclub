---
title: BLARE HackClub Project
github: "blare-hackclub"
description: Designing a PCB + 3D model of an alarm clock using HackClub BLARE tutorial + a light sensor.
created_at: "2026-12-2"
total_time: "10h"
---

# December 2, 2026: Planning features, budgeting GPIO, and finishing the schematic
<!-- fabricate:entry 5127 -->

Today I planned out what would make my clock different from the base BLARE design, and then built and cleaned up the full schematic in KiCad.

![image](https://fabricate.hackclub-assets.com/8a671c5e80e84343a83da70b8784ba06043c5622857b612a7d0f11399edfa364/image-png/sch.png)

**Picking a feature**

The base design is a XIAO ESP32C3, switches, a buzzer, and the 2.25" TFT. My first plan was a light sensor *and* a temp/humidity sensor (a BH1750 and an AHT20, both on I²C so they could share two wires). I decided to simplify my project in order to keep the extra parts affordable and make wiring easier.

**The GPIO problem**

The XIAO ESP32C3 only has 11 GPIO pins, and the screen, buzzer and 4 keys use all of them. Some things I learned from the planning docs while trying to free up pins:

- **RST** on the display can just be tied to 3.3V, which saves a pin.
- **CS** looks like it could be tied to GND, since the screen is the only thing on the SPI bus, but the docs say it's needed for some of the screen's boot-up stuff, so I kept it on a GPIO.
- **BL (backlight) is active low**, so the backlight turns on when the pin is LOW. The docs suggest tying it to GND, but I need it on a GPIO so I can dim it with PWM (the PWM is just inverted in code).

That only freed up one pin, and I²C needs two. I didn't want to give up a key or the auto-dimming, so I dropped the temp/humidity sensor and switched from the BH1750 to an **LDR (photoresistor)**. An LDR only needs a single analog pin.

**Wiring the LDR**

The LDR is set up as a voltage divider: 3.3V → LDR → D0 → 10kΩ → GND. When the room gets brighter, the LDR's resistance drops, so the voltage at D0 goes up. The code will map that reading to the backlight brightness.

Final pin map:

| Pin | Use |
| --- | --- |
| D0 | LDR (analog) |
| D1–D4 | SW1–SW4 |
| D5 | CS |
| D6 | BL (PWM dimming) |
| D7 | Buzzer |
| D8 | DC |
| D9 / D10 | SCL / SDA (SPI to screen) |
| RST | tied to 3.3V |

I was able to get the schematic to **0 ERC errors** and I am now working on designing the circuit board!

**Total time spent: 2h**

# December 5, 2026: Finishing PCB & Exporting
<!-- fabricate:entry 5128 -->

![image](https://fabricate.hackclub-assets.com/f628348e28b9d97b1170298e9651284d42e3d4b11a4c61a1a68f0d5c1714d0de/image-png/pcb.png)

Today I took the schematic all the way to a fully routed PCB with 0 DRC errors!

**Footprints**

I assigned footprints to everything I added on top of the base design:

- **LDR:** `OptoDevice:R_LDR_5.1x4.3mm_P3.4mm_Vertical` (fits a standard 5 mm GL5528)
- **10k resistor:** `Resistor_THT:R_Axial_DIN0207_L6.3mm_D2.5mm_P10.16mm_Horizontal`
- **Switches:** `SW_Cherry_MX_1.00u_PCB`
- **Screen header:** I originally had a female `PinSocket` footprint, but the kit has a *male* header, so I swapped it to `PinHeader_1x08_P2.54mm_Vertical`.

**Flipping parts to the back**

Following the guide, I flipped the XIAO, buzzer and screen header to the back, so only the switches and the LDR are on the front. The LDR has to stay on the front so it can see room light.

**3D models**

Some parts didn't have 3D models, so I downloaded STEP files for the XIAO ESP32C3 and a Cherry MX switch. A few things I learned:

- Both downloaded models use a "Y-up" coordinate system, while KiCad expects Z-up, so they showed up lying on their sides. They needed a −90° X rotation, plus a Z rotation and an offset, to sit on the pads correctly.
- I moved the model files into a `3d_models/` folder inside the project and linked them with `${KIPRJMOD}`.

**Final re-route**

After the XIAO rotation and the switch moves, I re-routed the whole board. Now, it is ready and my next step is CAD!

**Total time spent: 3h**

# December 6, 2026: Designing the case in Onshape
<!-- fabricate:entry 5129 -->

![image](https://fabricate.hackclub-assets.com/5858a87224ddca0a521fd849489a4ad2e967d822d2c88ed5ae5ee173cfa993a7/image-png/clock.png)

Today I designed the case around the finished PCB in Onshape.

**Importing the board**

I exported the PCB from KiCad as a STEP file (`CAD/BLARE.step`) and brought it into Onshape, so I could model the case right around the real board, switches and screen.

**Two-part case**

The case is two pieces:

- **Bottom case:** a shell with rounded corners that holds the PCB and the screen.
- **Top plate:** a flat lid with four screw holes in the corners that fasten it to the bottom case.

![image](https://fabricate.hackclub-assets.com/96cd8ea7d030ed2046d6970708831c9587a5cfb8c11e9a07065e51521b0597ba/image-png/case.png)

**Skills/Issues**

- **PCB Context** I couldn't get the PCB in-context design to work when designing my CAD case, so I ended up directly importing my PCB as a part into my part studio and building the case around it; I found it to be much easier!
- **Dimension tool** I had to use the dimension tool in order to set proper constraints as well as position my PCB correctly, because at first I had accidentally build a case offset to my circuit board.
- **Union** in order to avoid moving only one part on the PCB at a time, I learned to use the composite parts tool to join the PCB's separate parts into one circuit board for easier manipulation.

**Total time spent: 3h**

# December 7, 2026: Writing the firmware
<!-- fabricate:entry 5130 -->

![image](https://fabricate.hackclub-assets.com/6003321bf8d4098505f310648245c32ce7b6f36028c639d9ab7aaebd9bdbfe0e/image-png/firm.png)

Today I wrote the first version of the firmware (`Firmware/BLARE.ino`), starting from the BLARE example sketch for the screen.

**Matching the pins to my board**

The example sketch used pin numbers that didn't match my wiring, so I changed every pin to the XIAO's `D0`–`D10` names using my pin map from December 2. I checked each one against the nets on my PCB:

- **RST** is tied to 3.3V on my board, so it's set to `-1` in code (no pin).
- The **switches** connect to GND when pressed, so they use `INPUT_PULLUP` and read LOW when pressed.

**Faster screen**

The example drew to the screen with software SPI, which is slower. My SCL/SDA are on D9/D10, which aren't the XIAO's default SPI pins, but the ESP32 can route hardware SPI to almost any pin. So I call `SPI.begin(D9, -1, D10, D5)` before starting the screen, and now it uses hardware SPI.

**Auto-dimming with the LDR**

This is the feature that makes my clock different from the base design. The code reads the LDR on D0 (0–4095), smooths the reading so the screen doesn't flicker, and maps it to a backlight brightness. Since the backlight is **active low**, the PWM value is flipped (`255 - brightness`). I also set a minimum brightness so the screen never goes completely dark.

**Hardware test mode**
To make it easy to check everything after soldering, the buzzer chirps on startup, and pressing each key shows "SW1" to "SW4" on the screen with a different beep.

**Issues**
Due to not having a physical board to test on, I did not encounter any issues yet!

**Total time spent: 2h**
