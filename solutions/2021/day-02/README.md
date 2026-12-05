# 2021 · Day 02: Dive!

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/2

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A pilot uses simple movement commands to steer a submarine. The second interpretation introduces aim, affecting how depth changes.

## Original note from uploaded project
Steer a submarine from a course list, first without aim and then with it.

## Part 1 — Problem
Compute horizontal position times depth.

### Proposed solution / implementation approach
Apply forward/down/up updates.

Keep horizontal position and depth. Forward advances position; up and down directly change depth. Multiply the ending coordinates.

### Expected outcome
The first reproducible fixture gives 150. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-1/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 150.
  - Case 1: expected 150; actual 150
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 150.
  - Case 1: expected 150; actual 150
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 150.
  - Case 1: expected 150; actual 150

## Part 2 — Problem
Track aim and change depth when moving forward.

### Proposed solution / implementation approach
Update aim on down/up and depth += aim*forward distance.

Keep aim separately. Up and down modify aim; forward increases horizontal position and adds distance times aim to depth. Multiply the final coordinates.

### Expected outcome
The first reproducible fixture gives 900. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-2/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 900.
  - Case 1: expected 900; actual 900
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 900.
  - Case 1: expected 900; actual 900
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 900.
  - Case 1: expected 900; actual 900

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
