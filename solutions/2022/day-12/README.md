# 2022 · Day 12: Hill Climbing Algorithm

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/12

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The expedition needs a route up an elevation map to a destination. The second route may begin at any cell of the lowest elevation.

## Part 1 — Problem
Find shortest ascending route from S to E.

### Proposed solution / implementation approach
BFS with height increase at most one.

Assign S the lowest height and E the highest. Run one breadth-first search backwards from E: the backward step is legal when the predecessor is at least current height minus one. Look up the marked start’s distance.

### Expected outcome
The published heightmap gives 31 steps from the marked start.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 31, 27, -1, 27, 28.
  - Case 1: expected 31; actual 31
  - Case 2: expected 27; actual 27
  - Case 3: expected -1; actual -1
  - Case 4: expected 27; actual 27
  - Case 5: expected 28; actual 28
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 31, 27, -1, 27, 28.
  - Case 1: expected 31; actual 31
  - Case 2: expected 27; actual 27
  - Case 3: expected -1; actual -1
  - Case 4: expected 27; actual 27
  - Case 5: expected 28; actual 28
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 31, 27, -1, 27, 28.
  - Case 1: expected 31; actual 31
  - Case 2: expected 27; actual 27
  - Case 3: expected -1; actual -1
  - Case 4: expected 27; actual 27
  - Case 5: expected 28; actual 28

## Part 2 — Problem
Find shortest from any lowest-height cell.

### Proposed solution / implementation approach
Reverse BFS from E with reversed elevation constraint and minimize distance over height a.

Use the same backward distance map. Compare distances from all reachable height-zero cells, including S. A backward search obtains those distances without restarting BFS for every possible start.

### Expected outcome
Allowing all lowest cells on that map reduces the shortest route to 29.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 29, 26, -1, 26, 27.
  - Case 1: expected 29; actual 29
  - Case 2: expected 26; actual 26
  - Case 3: expected -1; actual -1
  - Case 4: expected 26; actual 26
  - Case 5: expected 27; actual 27
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 29, 26, -1, 26, 27.
  - Case 1: expected 29; actual 29
  - Case 2: expected 26; actual 26
  - Case 3: expected -1; actual -1
  - Case 4: expected 26; actual 26
  - Case 5: expected 27; actual 27
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 29, 26, -1, 26, 27.
  - Case 1: expected 29; actual 29
  - Case 2: expected 26; actual 26
  - Case 3: expected -1; actual -1
  - Case 4: expected 26; actual 26
  - Case 5: expected 27; actual 27

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
