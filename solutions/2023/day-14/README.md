# 2023 · Day 14: Parabolic Reflector Dish

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/14

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Heavy rocks roll across a tilting platform until stopped by a fixed cube or another rock. The beam load depends on how far north the rolling rocks settle.

## Part 1 — Problem
Find load after north tilt.

### Proposed solution / implementation approach
Compact round rocks within wall-separated column segments.

Visit each column from north to south, maintaining the first position available for a rolling rock. A cube starts a new segment, and a round rock advances the next available slot. Multiply each remaining rock’s count by its distance from the south edge.

### Expected outcome
The public platform puts a load of 136 on the north beams after one tilt.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 136, 4, 5, 0, 1, 22, 6.
  - Case 1: expected 136; actual 136
  - Case 2: expected 4; actual 4
  - Case 3: expected 5; actual 5
  - Case 4: expected 0; actual 0
  - Case 5: expected 1; actual 1
  - Case 6: expected 22; actual 22
  - Case 7: expected 6; actual 6
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 136, 4, 5, 0, 1, 22, 6.
  - Case 1: expected 136; actual 136
  - Case 2: expected 4; actual 4
  - Case 3: expected 5; actual 5
  - Case 4: expected 0; actual 0
  - Case 5: expected 1; actual 1
  - Case 6: expected 22; actual 22
  - Case 7: expected 6; actual 6
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 136, 4, 5, 0, 1, 22, 6.
  - Case 1: expected 136; actual 136
  - Case 2: expected 4; actual 4
  - Case 3: expected 5; actual 5
  - Case 4: expected 0; actual 0
  - Case 5: expected 1; actual 1
  - Case 6: expected 22; actual 22
  - Case 7: expected 6; actual 6

## Part 2 — Problem
Find load after billion spin cycles.

### Proposed solution / implementation approach
Simulate N/W/S/E tilts, detect repeated grid and skip periods.

Apply north, west, south and east in that order for one spin. Store the full board at the beginning of each spin. When a board repeats, the subsequent motion is identical and whole cycles of that period can be skipped; simulate only the remaining spins before measuring the load.

### Expected outcome
The same platform has load 64 after one billion complete spins. Custom rectangular and single-cell examples agree with a separate one-cell motion simulator.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 64, 3, 3, 0, 1, 11, 4.
  - Case 1: expected 64; actual 64
  - Case 2: expected 3; actual 3
  - Case 3: expected 3; actual 3
  - Case 4: expected 0; actual 0
  - Case 5: expected 1; actual 1
  - Case 6: expected 11; actual 11
  - Case 7: expected 4; actual 4
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 64, 3, 3, 0, 1, 11, 4.
  - Case 1: expected 64; actual 64
  - Case 2: expected 3; actual 3
  - Case 3: expected 3; actual 3
  - Case 4: expected 0; actual 0
  - Case 5: expected 1; actual 1
  - Case 6: expected 11; actual 11
  - Case 7: expected 4; actual 4
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 64, 3, 3, 0, 1, 11, 4.
  - Case 1: expected 64; actual 64
  - Case 2: expected 3; actual 3
  - Case 3: expected 3; actual 3
  - Case 4: expected 0; actual 0
  - Case 5: expected 1; actual 1
  - Case 6: expected 11; actual 11
  - Case 7: expected 4; actual 4

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
