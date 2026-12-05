# 2016 · Day 03: Squares With Three Sides

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/3

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A set of side lengths needs to be checked for valid triangles. The list turns out to encode the groups by columns instead of rows.

## Part 1 — Problem
Count valid horizontal triangles.

### Proposed solution / implementation approach
Sort each triple and check smallest two sum greater than largest.

Sort each triple and test whether the smaller two lengths sum to more than the largest. Equality gives a degenerate, invalid triangle.

### Expected outcome
A fixture containing 5,10,25 and 3,4,5 has one valid row.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 1.
  - Case 1: expected 3; actual 3
  - Case 2: expected 1; actual 1
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 1.
  - Case 1: expected 3; actual 3
  - Case 2: expected 1; actual 1
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 1.
  - Case 1: expected 3; actual 3
  - Case 2: expected 1; actual 1

## Part 2 — Problem
Interpret triangles vertically in groups of three rows.

### Proposed solution / implementation approach
Transpose each three-row block and apply the triangle test.

For each block of three rows, form one triple per column before applying the same strict inequality.

### Expected outcome
The six-row fixture in the test runner contains six valid column triangles.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 6.
  - Case 1: expected 6; actual 6
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 6.
  - Case 1: expected 6; actual 6
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 6.
  - Case 1: expected 6; actual 6

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
