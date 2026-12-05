# 2019 · Day 11: Space Police

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/11

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A patrol stops the spacecraft because its hull has no registration. To get moving again, the crew assembles a small painting robot and runs a program the elves sent from Earth.

## Part 1 — Problem
Count panels painted by Intcode robot.

### Proposed solution / implementation approach
Feed current panel color, consume paint/turn output pairs, track visited panels.

The Intcode machine pauses to request the color at the robot’s current coordinates. Read its outputs in two-value groups: apply the paint, turn the robot left or right, then move one grid square. Keep a separate set of touched panels so repainting a panel does not increase the count.

### Expected outcome
A two-cycle synthetic program uses sparse relative addressing to read the hull colors and paints exactly 2 panels.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 31, 2.
  - Case 1: expected 31; actual 31
  - Case 2: expected 2; actual 2
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 31, 2.
  - Case 1: expected 31; actual 31
  - Case 2: expected 2; actual 2
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 31, 2.
  - Case 1: expected 31; actual 31
  - Case 2: expected 2; actual 2

## Part 2 — Problem
Render registration from starting white panel.

### Proposed solution / implementation approach
Run with origin white and display final white cells.

Begin with the origin white, run the same controller, and crop the resulting image to the bounding box of the white panels. Split the six-row image at blank columns, trim outer padding, and identify letters using the attributed glyph table. Unrecognized shapes are rendered exactly as rows of # and ., and --raster always selects that diagnostic output.

### Expected outcome
A synthetic turn-only painting route produces the glyph A. Running the same input with --raster emits its exact six-row pixel pattern.

### Source code
- [Python](part-2/python/solution.py) — third-party data from Benjamin Soyka (MIT); https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a @ a64eb666f9ebdb2235533d96e65f77b07406775a; license notice in source; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — third-party data from Benjamin Soyka (MIT); https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a @ a64eb666f9ebdb2235533d96e65f77b07406775a; license notice in source; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — third-party data from Benjamin Soyka (MIT); https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a @ a64eb666f9ebdb2235533d96e65f77b07406775a; license notice in source; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): A, .##.
#..#
#..#
####
#..#
#..#, ##.
  - Case 1: expected A; actual A
  - Case 2: expected .##.
#..#
#..#
####
#..#
#..#; actual .##.
#..#
#..#
####
#..#
#..#; arguments: --raster
  - Case 3: expected ##; actual ##
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): A, .##.
#..#
#..#
####
#..#
#..#, ##.
  - Case 1: expected A; actual A
  - Case 2: expected .##.
#..#
#..#
####
#..#
#..#; actual .##.
#..#
#..#
####
#..#
#..#; arguments: --raster
  - Case 3: expected ##; actual ##
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): A, .##.
#..#
#..#
####
#..#
#..#, ##.
  - Case 1: expected A; actual A
  - Case 2: expected .##.
#..#
#..#
####
#..#
#..#; actual .##.
#..#
#..#
####
#..#
#..#; arguments: --raster
  - Case 3: expected ##; actual ##

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
