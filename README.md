# BLARE

BLARE is a desk alarm clock built on a custom PCB. It uses a XIAO ESP32C3, a TFT screen, four mechanical keys and a buzzer, all in a 3D-printed case. I added a light sensor (an LDR) to the base tutorial on HackClub as a personal/custom addition. The clock reads the room's brightness and dims the screen to match, so it's bright during the day and doesn't light up the room too much at night.

## Why I made it

I wanted to build the Hack Club BLARE clock, but also experiment with using light sensors. Hense I decided it would be interesting to control the screen's brightness using the sensors and making it easier to read during the night and day. This is my first project with Hack Club so I chose a simple design and tutorial to base the work on. 

## Pictures

### Full 3D model

You can view the full CAD model in [Onshape](https://cad.onshape.com/documents/7f53cdc722cf20efa44b1e84/w/4f1e55eb2dc3bb9a410b880e/e/4594890d774424dd0427693c).

![Full 3D model of the clock](Images/clock.png)

![Case with the top plate on](Images/case.png)

### Schematic

![Schematic](Images/sch.png)

### PCB

![PCB layout](Images/pcb.png)

### Wiring

| XIAO pin | Connected to |
| --- | --- |
| D0 | LDR |
| D1-D4 | SW1-SW4 |
| D5 | Screen CS |
| D6 | Screen backlight |
| D7 | Buzzer |
| D8 | Screen DC |
| D9 / D10 | Screen SCL / SDA |
| - | Screen RST tied to 3.3V |

## Repo layout

| Folder | Contents |
| --- | --- |
| [`PCB/`](PCB/) | KiCad project (schematic and PCB) |
| [`Gerbers/`](Gerbers/) | Gerber files, drill files and the KiCad BOM |
| [`CAD/`](CAD/) | STEP files and the full assembly in ([Onshape](https://cad.onshape.com/documents/7f53cdc722cf20efa44b1e84/w/4f1e55eb2dc3bb9a410b880e/e/4594890d774424dd0427693c)) |
| [`Firmware/`](Firmware/) | Arduino sketch for the XIAO ESP32C3 |
| [`Images/`](Images/) | Renders and screenshots |

## Bill of materials

The full BOM is in [`bom.csv`](bom.csv).