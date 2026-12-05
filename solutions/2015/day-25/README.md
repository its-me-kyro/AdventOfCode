# 2015 · Day 25: Let It Snow

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/25

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
An old machine assigns codes to positions on a grid, visiting diagonal lines in order. The input names the target position.

## Part 1 — Problem
Find code at a specified diagonal grid coordinate.

### Proposed solution / implementation approach
Compute its diagonal sequence index and use modular exponentiation of the multiplier.

Convert the requested row and column to a diagonal sequence index. The sequence is multiplicative modulo a fixed number, so fast modular exponentiation obtains the code without stepping through every earlier grid position.

### Expected outcome
Test case: row 1, column 1 → 20151125. See the reproducible fixture for the exact input.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 20151125, 31916031, 32451966, 27995004, 19610522.
  - Case 1: expected 20151125; actual 20151125
  - Case 2: expected 31916031; actual 31916031
  - Case 3: expected 32451966; actual 32451966
  - Case 4: expected 27995004; actual 27995004
  - Case 5: expected 19610522; actual 19610522
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 20151125, 31916031, 32451966, 27995004, 19610522.
  - Case 1: expected 20151125; actual 20151125
  - Case 2: expected 31916031; actual 31916031
  - Case 3: expected 32451966; actual 32451966
  - Case 4: expected 27995004; actual 27995004
  - Case 5: expected 19610522; actual 19610522
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 20151125, 31916031, 32451966, 27995004, 19610522.
  - Case 1: expected 20151125; actual 20151125
  - Case 2: expected 31916031; actual 31916031
  - Case 3: expected 32451966; actual 32451966
  - Case 4: expected 27995004; actual 27995004
  - Case 5: expected 19610522; actual 19610522

## Part 2 — Problem
Finish the event after earning the required stars.

### Proposed solution / implementation approach
No second computational puzzle; follow the official completion link.

### Expected outcome
Official event completion, not a numeric computation.

### Source code
Not applicable.

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
