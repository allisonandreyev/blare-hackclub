---
title: BLARE HackClub Project
github: "blare-hackclub"
description: Designing a PCB + 3D model of an alarm clock using HackClub BLARE tutorial + a light sensor.
created_at: "2026-12-2"
total_time: "2h"
---
## December 2, 2026: Planning features, budgeting GPIO, and finishing the schematic

Today I planned out what would make my clock different from the base BLARE design, and then built and cleaned up the full schematic in KiCad.

![image](Images/sch.png)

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

## December 5, 2026: Finishing PCB & Exporting

![image](Images/pcb.png)

Today I took the schematic all the way to a fully routed PCB with 0 DRC errors!

**Footprints**

I assigned footprints to everything I added on top of the base design:

- **LDR:** `OptoDevice:R_LDR_5.1x4.3mm_P3.4mm_Vertical` (fits a standard 5 mm GL5528)
- **10k resistor:** `Resistor_THT:R_Axial_DIN0207_L6.3mm_D2.5mm_P10.16mm_Horizontal`. It's through-hole, so it's easy to hand-solder.
- **Switches:** `SW_Cherry_MX_1.00u_PCB`, since the kit comes with MX-style switches
- **Screen header:** I originally had a female `PinSocket` footprint, but the kit has a *male* header, so I swapped it to `PinHeader_1x08_P2.54mm_Vertical`.

**Flipping parts to the back**

Following the guide, I flipped the XIAO, buzzer and screen header to the back, so only the switches and the LDR are on the front. The LDR has to stay on the front so it can see room light.

**3D models**

Some parts didn't have 3D models, so I downloaded STEP files for the XIAO ESP32C3 and a Cherry MX switch. A few things I learned:

- Both downloaded models use a "Y-up" coordinate system, while KiCad expects Z-up, so they showed up lying on their sides. They needed a −90° X rotation, plus a Z rotation and an offset, to sit on the pads correctly.
- I moved the model files into a `3d_models/` folder inside the project and linked them with `${KIPRJMOD}`. Before, they pointed at my Downloads folder, so they would have broken for anyone opening the repo.

**Final re-route**

After the XIAO rotation and the switch moves, I re-routed the whole board. Now, it is ready and my next step is CAD!

**Total time spent: 3h**