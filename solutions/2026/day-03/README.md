# 2026 · Day 03: Foggy Forest

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2026/day/3

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
At a foggy forest stop, the elves look for naturally grown trees. Repeated geometric arrangements reveal areas that may have been planted artificially.

## Part 1 — Problem
Count axis-aligned squares whose corners are trees.

### Proposed solution / implementation approach
For each top/bottom row pair, use row distance as side length and test four corners with sets.

Use each tree as a candidate upper-left corner. Try bounded positive side lengths, and count it only if the other three corners exist at the exact grid locations. The orientation makes each square unique.

### Expected outcome
Axis-aligned check via unordered corner quadruples: output 1. See the reproducible custom fixture for input.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — Corrected from uploaded static archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 30, 1.
  - Case 1: expected 30; actual 30
  - Case 2: expected 1; actual 1
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 30, 1.
  - Case 1: expected 30; actual 30
  - Case 2: expected 1; actual 1
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 30, 1.
  - Case 1: expected 30; actual 30
  - Case 2: expected 1; actual 1

## Part 2 — Problem
Count squares including rotated ones.

### Proposed solution / implementation approach
Enumerate pairs of trees as diagonals, rotate half-difference about midpoint, check integer corners and divide total by two.

A pair of opposite corners specifies a center and a half-diagonal. Rotating the vector by ninety degrees gives the other two corners. Reject half-grid coordinates, check the two points, and divide the total by two because each square has two diagonals.

### Expected outcome
All-square check via unordered corner quadruples: output 3. See the reproducible custom fixture for input.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — Corrected from uploaded static archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1, 50, 3.
  - Case 1: expected 1; actual 1
  - Case 2: expected 50; actual 50
  - Case 3: expected 3; actual 3
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1, 50, 3.
  - Case 1: expected 1; actual 1
  - Case 2: expected 50; actual 50
  - Case 3: expected 3; actual 3
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1, 50, 3.
  - Case 1: expected 1; actual 1
  - Case 2: expected 50; actual 50
  - Case 3: expected 3; actual 3

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
