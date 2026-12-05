# 2022 · Day 09: Rope Bridge

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/9

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The head of a rope follows numbered steps on a grid. Count the places its tail reaches, first with a short rope and then with ten knots.

## Part 1 — Problem
Count tail positions of two-knot rope.

### Proposed solution / implementation approach
Move head then adjust tail by sign of each delta when Chebyshev distance exceeds one.

Start both knots at the origin. Move the head one grid cell at a time; if the tail is more than one cell away on either axis, move it one step toward the head on each differing axis. Save every tail location, including the origin.

### Expected outcome
The shorter example visits 13 distinct tail positions with two knots.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 13, 88, 1, 20.
  - Case 1: expected 13; actual 13
  - Case 2: expected 88; actual 88
  - Case 3: expected 1; actual 1
  - Case 4: expected 20; actual 20
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 13, 88, 1, 20.
  - Case 1: expected 13; actual 13
  - Case 2: expected 88; actual 88
  - Case 3: expected 1; actual 1
  - Case 4: expected 20; actual 20
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 13, 88, 1, 20.
  - Case 1: expected 13; actual 13
  - Case 2: expected 88; actual 88
  - Case 3: expected 1; actual 1
  - Case 4: expected 20; actual 20

## Part 2 — Problem
Use ten knots.

### Proposed solution / implementation approach
Propagate same follower rule along chain and track last knot.

Apply that same follower rule along all ten knots in order after each head move. If one knot does not move, the rest do not need updating on that step. Count only distinct locations of the final knot.

### Expected outcome
The longer example visits 36 distinct tail positions with ten knots.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, 36, 1, 12.
  - Case 1: expected 1; actual 1
  - Case 2: expected 36; actual 36
  - Case 3: expected 1; actual 1
  - Case 4: expected 12; actual 12
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, 36, 1, 12.
  - Case 1: expected 1; actual 1
  - Case 2: expected 36; actual 36
  - Case 3: expected 1; actual 1
  - Case 4: expected 12; actual 12
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, 36, 1, 12.
  - Case 1: expected 1; actual 1
  - Case 2: expected 36; actual 36
  - Case 3: expected 1; actual 1
  - Case 4: expected 12; actual 12

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
