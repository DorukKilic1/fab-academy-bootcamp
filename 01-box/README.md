# 01 Cube

Status: Finished.

## 1. Purpose and Design Decisions

Our teacher gave us a cube, asked us to measure it and design the same one in Onshape. We will add electronics to it later in the bootcamp.

- Purpose: To make an exact copy of the cube on a 3D design interface.
- Dimensions: Cube Side Length: 67mm, Cube Height: 60mm, Side parts length: 54.1mm, side parts height: 2.5mm etc.
- Design decisions: I added dimensions to every sketch I created so that it can be scaled proportionally.

<img src="images/process-01.jpg" alt="Measuring the reference cube with a digital ruler" width="300" height="224">

Measuring The Cube

## 2. Tools, software and materials

| Item | Details |
|---|---|
| 3D Design | Onshape |
| Measuring | Digital Ruler |
| Display | 0.96 in OLED |

## 3. Design and fabrication process

### 3.1 Design

Onshape document: [Boot_Camp](https://cad.onshape.com/documents/700f41f7613bf712f36756ad/w/e2282bd356010de22d5f78ab/e/9e11097cf8adf3d62f581004)

I first measured all the parts of the example cube.
Then I started designing each part one by one in different Part Studios.
I chose to use multiple Part Studios so I could later create an assembly of the parts and check if I did it correctly with mate connectors.

| Part (Onshape tab) | What it is |
|---|---|
| Box | Main Body Of the Cube |
| Side parts (5 of them) | Side Panels Of The Cube |
| Lid Of Box | Top Cap Of The Box and A Hole For The Screen |
| lid of lid | The Part That is on The Lid Above The Screen Hole |
| Assembly 1 | An Assembly For Checking If a Part Fits |

<img src="images/design-01.png" alt="Final assembly in Onshape" width="300" height="224">

The assembly in Onshape.


### 3.2 Fabrication

The parts were 3D printed without any fails every time.

<img src="images/process-02.jpg" alt="Printing the cube on the 3D printer" width="300" height="224">

Printing


## 4. Problems, failed attempts and solutions

The images here are from the [Onshape document](https://cad.onshape.com/documents/700f41f7613bf712f36756ad/w/e2282bd356010de22d5f78ab/e/9e11097cf8adf3d62f581004)'s version history.

### Attempt 1

- What happened: I measured the magnet holes height wrong which caused the magnets to overflow the design.
- Why: I measured it wrong.
- Solution: Remeasure and redesign
- CAD: Onshape version history


<img src="images/fail-01.jpg" alt="Attempt 1" width="300" height="224">

### Attempt 2

- What happened: I couldn't make the lid of the cube fit the box, meaning the clips on their sides didn't match.
- Why: I think it was caused because of the lengths of the clips on their sides
- Solution: Change the lengths of the clips for both the designs
- CAD: Onshape version history


<img src="images/fail-02.jpg" alt="Attempt 2" width="300" height="224">

### Attempt 3

- What happened: The clips that are on the sides of the lid and cube still didn't fit.
- Why: I think it was caused because of the height length of the clips on the lid's design 
- Solution: I changed the height lengths of the clips on the lid's design.
- CAD: Onshape version history

<img src="images/fail-03.jpg" alt="Attempt 3" width="300" height="224">

## 5. What I learned

- How to design better
- How to make a parametric design
- How to document better

## 6. Final result and future improvements

### Final result

<img src="images/final-01.jpg" alt="Printed cube" width="300" height="224"> <img src="images/final-02.jpg" alt="Printed cube with the lid on" width="300" height="224">

Quality check:

- [x] Printed Cube Matches The Original cube
- [x] All Parts Fit
- [x] Magnets Line Up

### What I would improve

- The Design Of The Screen Part and The sides to make them more accurate to the original design.
- Next step: adding electronics

## Files

| File | Description |
|---|---|
| [Onshape document](https://cad.onshape.com/documents/700f41f7613bf712f36756ad/w/e2282bd356010de22d5f78ab/e/9e11097cf8adf3d62f581004) | CAD model (all parts and the assembly) |
| [Side parts 5 of them.3mf](files/Side%20parts%205%20of%20them.3mf) | Side parts Part Studio (3MF) |
| [Box.3mf](files/Box.3mf) | Box Part Studio (3MF) |
| [Lid Of Box.3mf](files/Lid%20Of%20Box.3mf) | Lid Of Box Part Studio (3MF) |
| [lid of lid.3mf](files/lid%20of%20lid.3mf) | lid of lid Part Studio (3MF) |
