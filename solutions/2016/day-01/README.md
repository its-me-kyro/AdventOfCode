# 2016 · Day 01: No Time for a Taxicab

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/1

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A route through a city uses turns and block counts. Find the distance from the start, then track the first intersection visited twice.

## Original note from uploaded project
Follow left and right turns on a grid. Report the taxicab distance, then the first place visited twice.

## Part 1 — Problem
Compute final Manhattan distance after turns and moves.

### Proposed solution / implementation approach
Update heading modulo four, then add vector times distance.

Update the direction on each turn, apply the full movement, then sum the absolute coordinate offsets from the origin.

### Expected outcome
R8, R4, R4, R8 gives distance 8.

### Source code
- [Python](part-1/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 8.
  - Case 1: expected 8; actual 8
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 8.
  - Case 1: expected 8; actual 8
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 8.
  - Case 1: expected 8; actual 8

## Part 2 — Problem
Find first revisited block.

### Proposed solution / implementation approach
Walk one unit at a time and stop on first repeated coordinate.

Advance one block at a time, not one instruction at a time. Store intersections in a set and stop at the first already-seen coordinate.

### Expected outcome
The same route revisits an intersection at distance 4.

### Source code
- [Python](part-2/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 4.
  - Case 1: expected 4; actual 4
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 4.
  - Case 1: expected 4; actual 4
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 4.
  - Case 1: expected 4; actual 4

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
