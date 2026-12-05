# 2021 · Day 22: Reactor Reboot

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/22

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The submarine reactor starts with every cube switched off. A sequence of instructions turns rectangular regions on or off, and later messages cover the full reactor.

## Part 1 — Problem
Count active cubes in initialization range.

### Proposed solution / implementation approach
Clip each instruction to the initialization cube, then keep disjoint active pieces.

Clip the three inclusive coordinate ranges of each instruction separately to the initialization box from −50 to 50. Discard the instruction only if the intersection is empty. Apply the remaining switch operations in order and sum the active volumes.

### Expected outcome
The four-step overlapping-cube example leaves 39 active cubes. A custom boundary fixture leaves 1 active cube after clipping.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 39, 1, 0, 125, 319, 703, 186, 845, 1030301.
  - Case 1: expected 39; actual 39
  - Case 2: expected 1; actual 1
  - Case 3: expected 0; actual 0
  - Case 4: expected 125; actual 125
  - Case 5: expected 319; actual 319
  - Case 6: expected 703; actual 703
  - Case 7: expected 186; actual 186
  - Case 8: expected 845; actual 845
  - Case 9: expected 1030301; actual 1030301
- JavaScript: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 39, 1, 0, 125, 319, 703, 186, 845, 1030301.
  - Case 1: expected 39; actual 39
  - Case 2: expected 1; actual 1
  - Case 3: expected 0; actual 0
  - Case 4: expected 125; actual 125
  - Case 5: expected 319; actual 319
  - Case 6: expected 703; actual 703
  - Case 7: expected 186; actual 186
  - Case 8: expected 845; actual 845
  - Case 9: expected 1030301; actual 1030301
- C++: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 39, 1, 0, 125, 319, 703, 186, 845, 1030301.
  - Case 1: expected 39; actual 39
  - Case 2: expected 1; actual 1
  - Case 3: expected 0; actual 0
  - Case 4: expected 125; actual 125
  - Case 5: expected 319; actual 319
  - Case 6: expected 703; actual 703
  - Case 7: expected 186; actual 186
  - Case 8: expected 845; actual 845
  - Case 9: expected 1030301; actual 1030301

## Part 2 — Problem
Count active volume for full coordinates.

### Proposed solution / implementation approach
Subtract intersections by splitting each existing cuboid into disjoint slabs; add new on cuboids and sum inclusive volumes.

Store the active volume as non-overlapping cuboids. For each instruction, remove its overlap from every existing cuboid by peeling off up to six disjoint slabs around that overlap. For an on instruction, append the complete new cuboid after removing duplicates. The volume is the sum of products of inclusive side lengths; exact integer arithmetic prevents overflow.

### Expected outcome
The four-step example still leaves 39 active cubes without clipping. The custom full signed-64-bit coordinate fixture verifies volume arithmetic larger than 128 bits.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 39, 8, 0, 125, 319, 703, 186, 845, 6277101735386680763495507056286727952638980837032266301439.
  - Case 1: expected 39; actual 39
  - Case 2: expected 8; actual 8
  - Case 3: expected 0; actual 0
  - Case 4: expected 125; actual 125
  - Case 5: expected 319; actual 319
  - Case 6: expected 703; actual 703
  - Case 7: expected 186; actual 186
  - Case 8: expected 845; actual 845
  - Case 9: expected 6277101735386680763495507056286727952638980837032266301439; actual 6277101735386680763495507056286727952638980837032266301439
- JavaScript: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 39, 8, 0, 125, 319, 703, 186, 845, 6277101735386680763495507056286727952638980837032266301439.
  - Case 1: expected 39; actual 39
  - Case 2: expected 8; actual 8
  - Case 3: expected 0; actual 0
  - Case 4: expected 125; actual 125
  - Case 5: expected 319; actual 319
  - Case 6: expected 703; actual 703
  - Case 7: expected 186; actual 186
  - Case 8: expected 845; actual 845
  - Case 9: expected 6277101735386680763495507056286727952638980837032266301439; actual 6277101735386680763495507056286727952638980837032266301439
- C++: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 39, 8, 0, 125, 319, 703, 186, 845, 6277101735386680763495507056286727952638980837032266301439.
  - Case 1: expected 39; actual 39
  - Case 2: expected 8; actual 8
  - Case 3: expected 0; actual 0
  - Case 4: expected 125; actual 125
  - Case 5: expected 319; actual 319
  - Case 6: expected 703; actual 703
  - Case 7: expected 186; actual 186
  - Case 8: expected 845; actual 845
  - Case 9: expected 6277101735386680763495507056286727952638980837032266301439; actual 6277101735386680763495507056286727952638980837032266301439

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
