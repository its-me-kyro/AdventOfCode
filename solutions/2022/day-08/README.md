# 2022 · Day 08: Treetop Tree House

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/8

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A grid records tree heights. Find which trees can be seen from outside, then look for the tree with the best combined view in four directions.

## Part 1 — Problem
Count trees visible from outside.

### Proposed solution / implementation approach
Scan rows/columns from four directions tracking running maxima.

Scan each row left-to-right and right-to-left and each column in both directions. Use a monotonic stack, popping strictly shorter trees. An empty stack means no earlier tree can block the view in that direction.

### Expected outcome
The 5 by 5 example has 21 visible trees.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 21, 6, 4, 18, 20, 30.
  - Case 1: expected 21; actual 21
  - Case 2: expected 6; actual 6
  - Case 3: expected 4; actual 4
  - Case 4: expected 18; actual 18
  - Case 5: expected 20; actual 20
  - Case 6: expected 30; actual 30
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 21, 6, 4, 18, 20, 30.
  - Case 1: expected 21; actual 21
  - Case 2: expected 6; actual 6
  - Case 3: expected 4; actual 4
  - Case 4: expected 18; actual 18
  - Case 5: expected 20; actual 20
  - Case 6: expected 30; actual 30
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 21, 6, 4, 18, 20, 30.
  - Case 1: expected 21; actual 21
  - Case 2: expected 6; actual 6
  - Case 3: expected 4; actual 4
  - Case 4: expected 18; actual 18
  - Case 5: expected 20; actual 20
  - Case 6: expected 30; actual 30

## Part 2 — Problem
Find maximum scenic score.

### Proposed solution / implementation approach
Compute viewing distance in each direction to first equal-or-higher tree; multiply.

After those pops, the top tree is the nearest equal-or-taller blocker. The difference in scan indexes gives viewing distance; with no blocker, use the distance to the edge. Multiply all four distances, using zero for a direction that starts at an edge.

### Expected outcome
Its largest scenic score is 8.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 8, 0, 0, 4, 4, 24.
  - Case 1: expected 8; actual 8
  - Case 2: expected 0; actual 0
  - Case 3: expected 0; actual 0
  - Case 4: expected 4; actual 4
  - Case 5: expected 4; actual 4
  - Case 6: expected 24; actual 24
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 8, 0, 0, 4, 4, 24.
  - Case 1: expected 8; actual 8
  - Case 2: expected 0; actual 0
  - Case 3: expected 0; actual 0
  - Case 4: expected 4; actual 4
  - Case 5: expected 4; actual 4
  - Case 6: expected 24; actual 24
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 8, 0, 0, 4, 4, 24.
  - Case 1: expected 8; actual 8
  - Case 2: expected 0; actual 0
  - Case 3: expected 0; actual 0
  - Case 4: expected 4; actual 4
  - Case 5: expected 4; actual 4
  - Case 6: expected 24; actual 24

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
