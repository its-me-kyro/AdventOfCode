# 2023 · Day 08: Haunted Wasteland

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/8

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A repeating set of left and right directions guides you along map connections. Several walkers start at different nodes in the second puzzle, and they must finish together.

## Part 1 — Problem
Count steps from AAA to ZZZ.

### Proposed solution / implementation approach
Cycle instructions while following graph edges.

The state is the node plus the current index in the repeating directions. Follow the map until the destination is reached, or until the same full state repeats with no destination visit.

### Expected outcome
The first published map in the fixtures reaches ZZZ in 2 steps.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, -1.
  - Case 1: expected 2; actual 2
  - Case 2: expected -1; actual -1
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, -1.
  - Case 1: expected 2; actual 2
  - Case 2: expected -1; actual -1
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, -1.
  - Case 1: expected 2; actual 2
  - Case 2: expected -1; actual -1

## Part 2 — Problem
Find simultaneous Z-ending visits from A-ending nodes.

### Proposed solution / implementation approach
Detect cycles of node/instruction states, combine valid residues via CRT; LCM only if structure permits.

For each start, record its transient prefix, cycle period, and every finish residue. Check the finite prefix directly. In the periodic region, combine compatible residue sets by generalized CRT, including non-coprime periods, then choose the smallest candidate not before the last transient ends.

### Expected outcome
In the published ghost map, the first shared finishing time is 6 steps. An independent non-coprime fixture first synchronizes at step 11.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 14 reproducible sample/custom case(s) passed; expected output(s): 6, 11, 9, -1, 2, 5, 4, -1, 7, 7, -1, 3, 5, 7.
  - Case 1: expected 6; actual 6
  - Case 2: expected 11; actual 11
  - Case 3: expected 9; actual 9
  - Case 4: expected -1; actual -1
  - Case 5: expected 2; actual 2
  - Case 6: expected 5; actual 5
  - Case 7: expected 4; actual 4
  - Case 8: expected -1; actual -1
  - Case 9: expected 7; actual 7
  - Case 10: expected 7; actual 7
  - Case 11: expected -1; actual -1
  - Case 12: expected 3; actual 3
  - Case 13: expected 5; actual 5
  - Case 14: expected 7; actual 7
- JavaScript: sample-tested — 14 reproducible sample/custom case(s) passed; expected output(s): 6, 11, 9, -1, 2, 5, 4, -1, 7, 7, -1, 3, 5, 7.
  - Case 1: expected 6; actual 6
  - Case 2: expected 11; actual 11
  - Case 3: expected 9; actual 9
  - Case 4: expected -1; actual -1
  - Case 5: expected 2; actual 2
  - Case 6: expected 5; actual 5
  - Case 7: expected 4; actual 4
  - Case 8: expected -1; actual -1
  - Case 9: expected 7; actual 7
  - Case 10: expected 7; actual 7
  - Case 11: expected -1; actual -1
  - Case 12: expected 3; actual 3
  - Case 13: expected 5; actual 5
  - Case 14: expected 7; actual 7
- C++: sample-tested — 14 reproducible sample/custom case(s) passed; expected output(s): 6, 11, 9, -1, 2, 5, 4, -1, 7, 7, -1, 3, 5, 7.
  - Case 1: expected 6; actual 6
  - Case 2: expected 11; actual 11
  - Case 3: expected 9; actual 9
  - Case 4: expected -1; actual -1
  - Case 5: expected 2; actual 2
  - Case 6: expected 5; actual 5
  - Case 7: expected 4; actual 4
  - Case 8: expected -1; actual -1
  - Case 9: expected 7; actual 7
  - Case 10: expected 7; actual 7
  - Case 11: expected -1; actual -1
  - Case 12: expected 3; actual 3
  - Case 13: expected 5; actual 5
  - Case 14: expected 7; actual 7

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
