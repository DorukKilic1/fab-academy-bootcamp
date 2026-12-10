# 02 QPAD.XIAO

Status: Finished.

This is the project where I learned soldering and electronics by building a QPAD.XIAO board.

## 1. Purpose and design decisions

QPAD.XIAO is a small board designed by Quentin Bolsee at MIT. It has a Seeed XIAO microcontroller, an OLED screen and multiple touch pads. I built the Hisar version.

- Purpose: To Learn Soldering and Electronics.
- Original design: [quentin.bolsee/qpad-xiao](https://forge.cba.mit.edu/quentin.bolsee/qpad-xiao)

## 2. Tools, software and materials

| Item | Details |
|---|---|
|Seeed XIAO ESP32-C6 |
| OLED 0,96 | The Board|
| Jumper Cables | TODO |
| Software | TODO |

Touch pad pins: Q0 = D10, Q1 = D9, Q2 = D8, Q3 = D1, Q4 = D7, Q5 = D0

## 3. Design and fabrication process

### 3.1 Soldering

TODO

<!-- <img src="images/process-01.jpg" alt="Soldering" width="300" height="224"> -->
I first started by soldering the electornics to the board.

### 3.2 Programming

TODO

<img src="images/process-02.jpg" alt="Snake start screen" width="300" height="224"> <img src="images/process-03.jpg" alt="Snake game running" width="300" height="224">

## 4. Problems, failed attempts and solutions

### Attempt 1

- What happened: The screen didint work.
- Why: I found out it was caused by the screen used in the example and the one given to us had differing pin slots which caused it to dsyfunction because it was in the wrong place.
- Solution: I used the copper wire and the solder tools to desolger the pins i soldered and I had to learn how to desolger for this. 

<!-- <img src="images/fail-01.jpg" alt="Problem" width="300" height="224"> -->

## 5. What I learned

- TODO

## 6. Final result and future improvements

<img src="images/final-01.jpg" alt="Front of the board" width="300" height="224"> <img src="images/final-02.jpg" alt="Back of the board" width="300" height="224">

https://github.com/user-attachments/assets/e911153c-c00b-4a30-927a-ca9615561db9

<!-- <img src="images/final-03.jpg" width="300" height="224"> -->

### What I would improve

- TODO

## Files

| File | Description |
|---|---|
| [Original QPAD.XIAO repo](https://forge.cba.mit.edu/quentin.bolsee/qpad-xiao) | Board design files |
| [QPAD_Snake_ESP32C6.bin](files/QPAD_Snake_ESP32C6.bin) | My code |
