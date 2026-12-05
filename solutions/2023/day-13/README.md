# 2023 · Day 13: Point of Incidence

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/13

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Several mapped fields appear reflected, but the boundary of a map does not always line up with its mirror. One bad tile changes where a reflection can be found.

## Part 1 — Problem
Find reflection scores across rows or columns.

### Proposed solution / implementation approach
Compare mirrored row/column pairs at every split; accept zero mismatches.

Try each gap between adjacent rows and each gap between columns as an axis. Compare matching positions equally far from that axis only while both are inside the map. Accept the unique axis whose overlapping cells all match and apply its horizontal or vertical weight.

### Expected outcome
The two public maps have a total reflection score of 405.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 405, 100, 1, 100, 1, 100, 1.
  - Case 1: expected 405; actual 405
  - Case 2: expected 100; actual 100
  - Case 3: expected 1; actual 1
  - Case 4: expected 100; actual 100
  - Case 5: expected 1; actual 1
  - Case 6: expected 100; actual 100
  - Case 7: expected 1; actual 1
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 405, 100, 1, 100, 1, 100, 1.
  - Case 1: expected 405; actual 405
  - Case 2: expected 100; actual 100
  - Case 3: expected 1; actual 1
  - Case 4: expected 100; actual 100
  - Case 5: expected 1; actual 1
  - Case 6: expected 100; actual 100
  - Case 7: expected 1; actual 1
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 405, 100, 1, 100, 1, 100, 1.
  - Case 1: expected 405; actual 405
  - Case 2: expected 100; actual 100
  - Case 3: expected 1; actual 1
  - Case 4: expected 100; actual 100
  - Case 5: expected 1; actual 1
  - Case 6: expected 100; actual 100
  - Case 7: expected 1; actual 1

## Part 2 — Problem
Find new reflection with exactly one smudge.

### Proposed solution / implementation approach
Count total mismatches and select split with exactly one.

Instead of editing every tile, count how many overlapping cell pairs disagree at each axis. Exactly one disagreement means one corrected cell can create the reflection; zero disagreements is the old criterion and does not qualify.

### Expected outcome
With exactly one smudge corrected per pattern, the same maps have total score 400. Custom maps were also checked by physically changing every candidate cell and comparing reflections again.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 400, 1, 100, 10, 1000, 1, 100.
  - Case 1: expected 400; actual 400
  - Case 2: expected 1; actual 1
  - Case 3: expected 100; actual 100
  - Case 4: expected 10; actual 10
  - Case 5: expected 1000; actual 1000
  - Case 6: expected 1; actual 1
  - Case 7: expected 100; actual 100
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 400, 1, 100, 10, 1000, 1, 100.
  - Case 1: expected 400; actual 400
  - Case 2: expected 1; actual 1
  - Case 3: expected 100; actual 100
  - Case 4: expected 10; actual 10
  - Case 5: expected 1000; actual 1000
  - Case 6: expected 1; actual 1
  - Case 7: expected 100; actual 100
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 400, 1, 100, 10, 1000, 1, 100.
  - Case 1: expected 400; actual 400
  - Case 2: expected 1; actual 1
  - Case 3: expected 100; actual 100
  - Case 4: expected 10; actual 10
  - Case 5: expected 1000; actual 1000
  - Case 6: expected 1; actual 1
  - Case 7: expected 100; actual 100

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
