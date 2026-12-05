# 2023 · Day 22: Sand Slabs

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/22

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
As suspended bricks fall, some end up resting on several neighbors. Find which ones can be safely removed and how far a failure can spread through the stack.

## Part 1 — Problem
Count bricks safely removable after settling.

### Proposed solution / implementation approach
Sort by bottom z, drop to highest overlapping support, build support graph.

Sort bricks by their original bottom. An XY overlap identifies a possible supporter; only previously settled tops at the maximum height touch the dropped brick. Removal is safe when each directly supported brick has an additional support.

### Expected outcome
Five bricks can be removed safely in the published seven-brick stack.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 5, 8, 9, 10, 10, 10, 11, 10, 10, 10, 12.
  - Case 1: expected 5; actual 5
  - Case 2: expected 8; actual 8
  - Case 3: expected 9; actual 9
  - Case 4: expected 10; actual 10
  - Case 5: expected 10; actual 10
  - Case 6: expected 10; actual 10
  - Case 7: expected 11; actual 11
  - Case 8: expected 10; actual 10
  - Case 9: expected 10; actual 10
  - Case 10: expected 10; actual 10
  - Case 11: expected 12; actual 12
- JavaScript: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 5, 8, 9, 10, 10, 10, 11, 10, 10, 10, 12.
  - Case 1: expected 5; actual 5
  - Case 2: expected 8; actual 8
  - Case 3: expected 9; actual 9
  - Case 4: expected 10; actual 10
  - Case 5: expected 10; actual 10
  - Case 6: expected 10; actual 10
  - Case 7: expected 11; actual 11
  - Case 8: expected 10; actual 10
  - Case 9: expected 10; actual 10
  - Case 10: expected 10; actual 10
  - Case 11: expected 12; actual 12
- C++: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 5, 8, 9, 10, 10, 10, 11, 10, 10, 10, 12.
  - Case 1: expected 5; actual 5
  - Case 2: expected 8; actual 8
  - Case 3: expected 9; actual 9
  - Case 4: expected 10; actual 10
  - Case 5: expected 10; actual 10
  - Case 6: expected 10; actual 10
  - Case 7: expected 11; actual 11
  - Case 8: expected 10; actual 10
  - Case 9: expected 10; actual 10
  - Case 10: expected 10; actual 10
  - Case 11: expected 12; actual 12

## Part 2 — Problem
Sum cascading falls after removing each brick.

### Proposed solution / implementation approach
For each removal propagate when all supports are gone.

For each removed brick, make a fresh copy of support counters. As each fallen brick is processed, decrement the counters of bricks directly above it. Enqueue a brick when its last support is gone. Count falls beyond the initial removal and sum across all starting bricks.

### Expected outcome
The same example has seven secondary falls summed across all removals, verified alongside an independent voxel re-drop oracle.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 7, 13, 13, 7, 7, 7, 5, 6, 7, 7, 3.
  - Case 1: expected 7; actual 7
  - Case 2: expected 13; actual 13
  - Case 3: expected 13; actual 13
  - Case 4: expected 7; actual 7
  - Case 5: expected 7; actual 7
  - Case 6: expected 7; actual 7
  - Case 7: expected 5; actual 5
  - Case 8: expected 6; actual 6
  - Case 9: expected 7; actual 7
  - Case 10: expected 7; actual 7
  - Case 11: expected 3; actual 3
- JavaScript: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 7, 13, 13, 7, 7, 7, 5, 6, 7, 7, 3.
  - Case 1: expected 7; actual 7
  - Case 2: expected 13; actual 13
  - Case 3: expected 13; actual 13
  - Case 4: expected 7; actual 7
  - Case 5: expected 7; actual 7
  - Case 6: expected 7; actual 7
  - Case 7: expected 5; actual 5
  - Case 8: expected 6; actual 6
  - Case 9: expected 7; actual 7
  - Case 10: expected 7; actual 7
  - Case 11: expected 3; actual 3
- C++: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 7, 13, 13, 7, 7, 7, 5, 6, 7, 7, 3.
  - Case 1: expected 7; actual 7
  - Case 2: expected 13; actual 13
  - Case 3: expected 13; actual 13
  - Case 4: expected 7; actual 7
  - Case 5: expected 7; actual 7
  - Case 6: expected 7; actual 7
  - Case 7: expected 5; actual 5
  - Case 8: expected 6; actual 6
  - Case 9: expected 7; actual 7
  - Case 10: expected 7; actual 7
  - Case 11: expected 3; actual 3

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
