# 2016 · Day 24: Air Duct Spelunking

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/24

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A small maintenance robot has to visit numbered points inside a maze of ducts. The floor plan shows which grid cells are passable and where each checkpoint is located.

## Part 1 — Problem
Find shortest tour visiting all numbered points from zero.

### Proposed solution / implementation approach
BFS pairwise grid distances then subset DP or permutations.

Run breadth-first search from each marked cell to find shortest corridor distances. Use subset dynamic programming to track the least cost of reaching each last marker after visiting a given subset. Start at marker 0 and minimize over all final markers.

### Expected outcome
The worked duct map takes 14 steps to visit every marker from 0.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 14, 4, -1, 0.
  - Case 1: expected 14; actual 14
  - Case 2: expected 4; actual 4
  - Case 3: expected -1; actual -1
  - Case 4: expected 0; actual 0
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 14, 4, -1, 0.
  - Case 1: expected 14; actual 14
  - Case 2: expected 4; actual 4
  - Case 3: expected -1; actual -1
  - Case 4: expected 0; actual 0
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 14, 4, -1, 0.
  - Case 1: expected 14; actual 14
  - Case 2: expected 4; actual 4
  - Case 3: expected -1; actual -1
  - Case 4: expected 0; actual 0

## Part 2 — Problem
Return to zero after visiting all points.

### Proposed solution / implementation approach
Add final distance back to starting point.

Keep the same shortest-distance and subset tables, but add the distance back to marker 0 to each candidate final cost. This chooses a minimum closed tour rather than the best path with a free endpoint.

### Expected outcome
The same map takes 20 steps when the robot must return to 0.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 20, 8, -1, 0.
  - Case 1: expected 20; actual 20
  - Case 2: expected 8; actual 8
  - Case 3: expected -1; actual -1
  - Case 4: expected 0; actual 0
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 20, 8, -1, 0.
  - Case 1: expected 20; actual 20
  - Case 2: expected 8; actual 8
  - Case 3: expected -1; actual -1
  - Case 4: expected 0; actual 0
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 20, 8, -1, 0.
  - Case 1: expected 20; actual 20
  - Case 2: expected 8; actual 8
  - Case 3: expected -1; actual -1
  - Case 4: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
