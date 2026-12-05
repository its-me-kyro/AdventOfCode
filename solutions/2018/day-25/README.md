# 2018 · Day 25: Four-Dimensional Adventure

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/25

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Four-dimensional points link together when they are close enough, and links can connect points transitively.

## Part 1 — Problem
Count constellations of 4D points.

### Proposed solution / implementation approach
Union pairs with Manhattan distance at most three, count roots.

Check Manhattan distance for each pair and union every pair within distance three. The number of distinct set roots is the number of constellations.

### Expected outcome
A custom cluster with duplicate zero coordinates and points at x=3 and x=6 stays connected. A point at x=−4 is separate, so there are two constellations.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 2; actual 2
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 2; actual 2
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 2; actual 2

## Part 2 — Problem
Complete event star requirement.

### Proposed solution / implementation approach
No second computational task.

### Expected outcome
Official event completion, not a numeric computation.

### Source code
Not applicable.

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
