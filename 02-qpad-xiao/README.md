# 02 QPAD.XIAO

Status: Finished.

This is the project where I learned soldering and electronics by building a QPAD XIAO board.

## 1. Purpose and design decisions

QPAD XIAO is a small board designed by Quentin Bolsee at MIT. It has a Seeed XIAO microcontroller, an OLED screen and multiple touch pads. I soldered the Hisar version.

- Purpose: To Learn Soldering and Electronics.
- Original design: [quentin.bolsee/qpad-xiao](https://forge.cba.mit.edu/quentin.bolsee/qpad-xiao)

## 2. Tools, software and materials

| Item | Details |
|---|---|
|Seeed XIAO ESP32-C6 |
| OLED 0.96 | The Board|
| Jumper Cables | TODO |
| Software | TODO |

## 3. Design and fabrication process

### 3.1 Soldering
I first watched the guide for soldering on https://pub.cba.mit.edu/quentin.bolsee/qpad-page/soldering/.
I watched how the tutorial did the soldering and copied it. I soldered the board and the pins successfully.

### 3.2 Programming

I thought about what I could make the board do and the screen to show. I decided on making the board play the snake game and have the board for its controls.
I vibe coded with Claude. I gave it prompts to make it code a file to make a short snake game and have a spinning image if the user wins.

<img src="images/process-02.jpg" alt="Snake start screen" width="300" height="224"> <img src="images/process-03.jpg" alt="Snake game running" width="300" height="224">

## 4. Problems, failed attempts and solutions

### Attempt 1

- What happened: The screen didn't work.
- Why: I found out it was caused by the screen used in the example and the one given to us had differing pin slots which caused it to dysfunction because it was in the wrong place.
- Solution: I used the copper wire and the soldering tools to desolder the pins. After that I used jumper cables to solder the pins to the correct locations on the display.

<!-- <img src="images/fail-01.jpg" alt="Problem" width="300" height="224"> -->

## 5. What I learned

- How to solder
- How to desolder
- How to document better
- How to connect electronics
- The purpose of some electronics
- What would cause a short circuit
- How to document better

## 6. Final result and future improvements

<img src="images/final-01.jpg" alt="Front of the board" width="300" height="224"> <img src="images/final-02.jpg" alt="Back of the board" width="300" height="224">

https://github.com/user-attachments/assets/e911153c-c00b-4a30-927a-ca9615561db9

<!-- <img src="images/final-03.jpg" width="300" height="224"> -->

### What I would improve

I would shorten the jumper cables so that it looks better. I would also add a stand for the screen to be on so that it is secured in place.

## Files

| File | Description |
|---|---|
| [Original QPAD.XIAO repo](https://forge.cba.mit.edu/quentin.bolsee/qpad-xiao) | Board design files |
| [QPAD_Snake_ESP32C6.bin](files/QPAD_Snake_ESP32C6.bin) | My code |
