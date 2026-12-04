---
title: BLARE HackClub Project
github: "blare-hackclub"
description: Designing a PCB + 3D model of an alarm clock using HackClub BLARE tutorial + a light sensor.
created_at: "2026-12-2"
total_time: "2h"
---
## December 2, 2026: Planning features, budgeting GPIO, and finishing the schematic

Today I planned out what would make my clock different from the base BLARE design, and then built and cleaned up the full schematic in KiCad.

![image](sch.png)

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

