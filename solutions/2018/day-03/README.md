# 2018 · Day 03: No Matter How You Slice It

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/3

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Several elves have marked rectangular areas on the same fabric. Find how much overlaps and which claim remains undisturbed.

## Part 1 — Problem
Count overlapping fabric squares.

### Proposed solution / implementation approach
Increment grid coverage for each rectangle.

Count each unit square covered by each rectangle. A square contributes to the overlap only if at least two claims cover it.

### Expected outcome
The three-rectangle example has 4 overlapping square units.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 4.
  - Case 1: expected 4; actual 4
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 4.
  - Case 1: expected 4; actual 4
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 4.
  - Case 1: expected 4; actual 4

## Part 2 — Problem
Find nonoverlapping claim.

### Proposed solution / implementation approach
Check every cell of each claim has coverage one.

Check each claim against those same counts. The one with count one at every covered unit square does not overlap another claim.

### Expected outcome
The same example leaves claim 3 nonoverlapping.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 3.
  - Case 1: expected 3; actual 3
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 3.
  - Case 1: expected 3; actual 3
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 3.
  - Case 1: expected 3; actual 3

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
