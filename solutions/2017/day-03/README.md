# 2017 · Day 03: Spiral Memory

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/3

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A square spiral organizes memory addresses. First find the distance to the center, then generate a second sequence by summing nearby cells.

## Part 1 — Problem
Find Manhattan distance of an integer in square spiral.

### Proposed solution / implementation approach
Find enclosing odd-square ring and distance to nearest side midpoint.

Find the square ring that contains the address. Moving to the middle of its side and then to the center yields the shortest grid distance.

### Expected outcome
Address 12 is 3 steps from the center.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 3, 31, 0.
  - Case 1: expected 3; actual 3
  - Case 2: expected 31; actual 31
  - Case 3: expected 0; actual 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 3, 31, 0.
  - Case 1: expected 3; actual 3
  - Case 2: expected 31; actual 31
  - Case 3: expected 0; actual 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 3, 31, 0.
  - Case 1: expected 3; actual 3
  - Case 2: expected 31; actual 31
  - Case 3: expected 0; actual 0

## Part 2 — Problem
Find first neighbor-sum spiral value above input.

### Proposed solution / implementation approach
Generate spiral coordinates and sum eight already-filled neighbors.

Visit cells in spiral order and store each value in a coordinate map. A new cell adds all previously written values at its eight neighboring coordinates. Stop when the value first exceeds the input.

### Expected outcome
The first generated value above 747 is 806.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 806, 2.
  - Case 1: expected 806; actual 806
  - Case 2: expected 2; actual 2
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 806, 2.
  - Case 1: expected 806; actual 806
  - Case 2: expected 2; actual 2
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 806, 2.
  - Case 1: expected 806; actual 806
  - Case 2: expected 2; actual 2

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
