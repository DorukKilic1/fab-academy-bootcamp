# 03 Cube (PCB)

Status: Finished.


## 1. Purpose and design decisions

This project was an addition to the first project. I had to learn how to design PCBs and use electronics so the cube could play a Snake game and use its sides as buttons.

- Purpose: To learn how to design a PCB, solder on it and use electronics with it. In the final design you should be able to play a Snake game by using the cube's sides as controls.
- Dimensions: Board Length: 51mm, Board Width: 36mm, Cut Depth: 1.8mm, Trace Depth: 0.1mm
- Key design decisions and why: I had to make sure that the board I designed would fit inside the cube.

## 2. Tools, software and materials

| Item | Details |
|---|---|
| PCB Milling Machine | Roland SRM-20 |
| Testing | Multimeter |
| PCB Design | KiCad |
| Modifying the SVG File | Inkscape |
| Milling Software | Mods and Roland |

### Parts on the PCB

| Part | Amount | Details |
|---|---|---|
| Seeed XIAO ESP32-S3 | 1 | The microcontroller |
| 1x7 Male Pin Header | 2 | Soldered onto the XIAO |
| 1x3 Female Pin Socket | 2 | To plug in electronics |
| 1x4 Female Pin Socket | 4 | To plug in electronics |
| 0 Ohm Resistor | 1 | It stops the GND and 3V3 traces from touching |
| LiPo Battery (3.7V) | 1 | Powers the cube without a cable |
| Battery Switch | 1 | To turn the battery on and off |
| OLED 0.96 | 1 | The screen that shows the game |
| Copper Tape | 4 | Goes behind each side to sense touch |

## 3. Design and fabrication process

### 3.1 Design

I first used Claude to tell me which electronic components I was going to need.

After that I downloaded KiCad and the Fab library for it.

I opened KiCad and used the Fab library's symbols to create a PCB schematic and a design from it.

<img src="images/design-01.png" alt="PCB design in KiCad" width="300" height="224">

My PCB design in KiCad

<img src="images/design-02.png" alt="Schematic in KiCad" width="300" height="224">

My schematic in KiCad

I opened the SVG file in Inkscape and used fit to frame to crop it.

### 3.2 Fabrication

After that I used [my teacher Senanur's documentation](https://fabacademy.org/2026/labs/hisar/students/senanur-duzenli/week-8/) to check which settings she used on Mods and used them to make the RML files.

I milled the PCB on the Roland SRM-20, traces first and then the outline. The first try failed because I forgot to change some of the settings, so I reopened Mods and fixed them.

<img src="images/process-01.jpg" alt="Milling the PCB" width="300" height="224">

PCB milling

https://github.com/user-attachments/assets/acd034b8-c9d8-41ff-bb1e-27a70104be8c

PCB milling video

My second try was successful and I started soldering the sockets onto the PCB.

<img src="images/final-01.jpg" alt="The soldered PCB" width="300" height="224">

Soldering the sockets

I soldered the pin headers onto the XIAO as well and started connecting each part.

The code was written by Claude.

My board worked when I used USB for power, so I got a LiPo battery and soldered one of its cables to the XIAO and the other to a switch, so I can turn it off and the battery doesn't drain.

I put all the cables inside the cube and ran the game again. It worked.

### 3.3 Mods settings

| Setting | F.Cu | Edge Cuts |
|---|---|---|
| Program | Roland SRM-20 mill 2D PCB | Roland SRM-20 mill 2D PCB |
| Tool Diameter | 0.4mm | 1mm |
| Cut Depth | 0.1mm | 0.6mm |
| Max Depth | 0.1mm | 1.8mm |
| Offset Number | 1 | 1 |
| Speed | 4mm/s | 6mm/s |
| Origin (x, y, z) | 0, 0, 0 | 0, 0, 0 |
| Jog Height | 3mm | 3mm |

## 4. Problems, failed attempts and solutions

Every attempt that didn't work and what I changed for the next one.

### Attempt 1

- What happened: I missed some of the settings I should've changed on Mods.
- Why: I thought they were set.
- Solution: I re-uploaded the file to Mods and made the RML file again with the correct settings.
- Files: [DDfcu-v1.rml](files/DDfcu-v1.rml) and [DDEdgeCut-v1.rml](files/DDEdgeCut-v1.rml)

## 5. What I learned

Knowledge and skills I gained during the process.

- How to do a PCB design
- How to mill a PCB design
- How to use electronics better
- How to make sure that an electronics design you've made doesn't short circuit
- How to use a switch and a battery.
- How capacitive touch works and how to integrate it with the XIAO ESP32-S3

## 6. Final result and future improvements

### Final result

<img src="images/final-02.jpg" alt="The final cube" width="300" height="224">

The finished cube

https://github.com/user-attachments/assets/c0f3a372-450a-44c8-9695-be461e866e74

The start screen

https://github.com/user-attachments/assets/5e143bfd-69f1-49fa-a5a8-71a5132b69fc

Controlling Snake by touch

Quality check:

- [x] It doesn't short circuit
- [x] The board fits the cube
- [x] The screen works
- [x] The controls work

### What I would improve

- I would make the cables color coded so it's easier for me to know which cable does what.
- I would shorten the cables so they fit better inside the cube.

## Files

| File | Description |
|---|---|
| [delete.kicad_sch](files/delete.kicad_sch) | KiCad schematic |
| [delete.kicad_pcb](files/delete.kicad_pcb) | KiCad PCB design |
| [delete.kicad_pro](files/delete.kicad_pro) | KiCad project file |
| [delete-F_Cu.svg](files/delete-F_Cu.svg) | SVG of the traces |
| [delete-Edge_Cuts.svg](files/delete-Edge_Cuts.svg) | SVG of the board outline |
| [DDfcu-v2.rml](files/DDfcu-v2.rml) | Milling file for the traces |
| [DDEdgeCut-v2.rml](files/DDEdgeCut-v2.rml) | Milling file for cutting out the board |
| [DDfcu-v1.rml](files/DDfcu-v1.rml) | Failed milling file for the traces (Attempt 1) |
| [DDEdgeCut-v1.rml](files/DDEdgeCut-v1.rml) | Failed milling file for cutting out the board (Attempt 1) |
| [snake_cube.ino](files/snake_cube.ino) | The Snake game code for the cube |
