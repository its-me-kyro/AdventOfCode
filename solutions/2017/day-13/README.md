# 2017 · Day 13: Packet Scanners

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/13

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A passage is guarded by scanners that move back and forth. Measure the severity of an immediate crossing, then find a departure delay that avoids all scanners.

## Part 1 — Problem
Compute severity of caught firewall layers.

### Proposed solution / implementation approach
Layer catches at t divisible by 2(range-1); sum depth*range.

For range r above one, the scanner returns to the top every 2(r−1) steps. With immediate departure, layer d is reached at time d. Each caught layer contributes its depth times its range; a stationary range-one scanner always catches.

### Expected outcome
On the published example, an immediate crossing has severity 24.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 14 reproducible sample/custom case(s) passed; expected output(s): 24, 7, 0, 0, 0, 0, 132, 36, 96, 128, 144, 8, 60, 44.
  - Case 1: expected 24; actual 24
  - Case 2: expected 7; actual 7
  - Case 3: expected 0; actual 0
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 132; actual 132
  - Case 8: expected 36; actual 36
  - Case 9: expected 96; actual 96
  - Case 10: expected 128; actual 128
  - Case 11: expected 144; actual 144
  - Case 12: expected 8; actual 8
  - Case 13: expected 60; actual 60
  - Case 14: expected 44; actual 44
- JavaScript: sample-tested — 14 reproducible sample/custom case(s) passed; expected output(s): 24, 7, 0, 0, 0, 0, 132, 36, 96, 128, 144, 8, 60, 44.
  - Case 1: expected 24; actual 24
  - Case 2: expected 7; actual 7
  - Case 3: expected 0; actual 0
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 132; actual 132
  - Case 8: expected 36; actual 36
  - Case 9: expected 96; actual 96
  - Case 10: expected 128; actual 128
  - Case 11: expected 144; actual 144
  - Case 12: expected 8; actual 8
  - Case 13: expected 60; actual 60
  - Case 14: expected 44; actual 44
- C++: sample-tested — 14 reproducible sample/custom case(s) passed; expected output(s): 24, 7, 0, 0, 0, 0, 132, 36, 96, 128, 144, 8, 60, 44.
  - Case 1: expected 24; actual 24
  - Case 2: expected 7; actual 7
  - Case 3: expected 0; actual 0
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 132; actual 132
  - Case 8: expected 36; actual 36
  - Case 9: expected 96; actual 96
  - Case 10: expected 128; actual 128
  - Case 11: expected 144; actual 144
  - Case 12: expected 8; actual 8
  - Case 13: expected 60; actual 60
  - Case 14: expected 44; actual 44

## Part 2 — Problem
Find smallest safe delay.

### Proposed solution / implementation approach
Test delay against modular forbidden residues; accelerate with residue sieving if needed.

Each layer forbids the delay residue −d modulo its scanner period. Combine small periods by lifting surviving residues to a common multiple. Check remaining constraints against these residues in ascending delay order. A full period with no surviving delay, or a stationary scanner, proves impossibility.

### Expected outcome
The first safe delay for the published example is 10.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 14 reproducible sample/custom case(s) passed; expected output(s): 10, -1, -1, 2, -1, 0, -1, 3, 2, 7, 1, 7, 2, -1.
  - Case 1: expected 10; actual 10
  - Case 2: expected -1; actual -1
  - Case 3: expected -1; actual -1
  - Case 4: expected 2; actual 2
  - Case 5: expected -1; actual -1
  - Case 6: expected 0; actual 0
  - Case 7: expected -1; actual -1
  - Case 8: expected 3; actual 3
  - Case 9: expected 2; actual 2
  - Case 10: expected 7; actual 7
  - Case 11: expected 1; actual 1
  - Case 12: expected 7; actual 7
  - Case 13: expected 2; actual 2
  - Case 14: expected -1; actual -1
- JavaScript: sample-tested — 14 reproducible sample/custom case(s) passed; expected output(s): 10, -1, -1, 2, -1, 0, -1, 3, 2, 7, 1, 7, 2, -1.
  - Case 1: expected 10; actual 10
  - Case 2: expected -1; actual -1
  - Case 3: expected -1; actual -1
  - Case 4: expected 2; actual 2
  - Case 5: expected -1; actual -1
  - Case 6: expected 0; actual 0
  - Case 7: expected -1; actual -1
  - Case 8: expected 3; actual 3
  - Case 9: expected 2; actual 2
  - Case 10: expected 7; actual 7
  - Case 11: expected 1; actual 1
  - Case 12: expected 7; actual 7
  - Case 13: expected 2; actual 2
  - Case 14: expected -1; actual -1
- C++: sample-tested — 14 reproducible sample/custom case(s) passed; expected output(s): 10, -1, -1, 2, -1, 0, -1, 3, 2, 7, 1, 7, 2, -1.
  - Case 1: expected 10; actual 10
  - Case 2: expected -1; actual -1
  - Case 3: expected -1; actual -1
  - Case 4: expected 2; actual 2
  - Case 5: expected -1; actual -1
  - Case 6: expected 0; actual 0
  - Case 7: expected -1; actual -1
  - Case 8: expected 3; actual 3
  - Case 9: expected 2; actual 2
  - Case 10: expected 7; actual 7
  - Case 11: expected 1; actual 1
  - Case 12: expected 7; actual 7
  - Case 13: expected 2; actual 2
  - Case 14: expected -1; actual -1

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
