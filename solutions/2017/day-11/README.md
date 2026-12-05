# 2017 · Day 11: Hex Ed

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/11

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A small program has lost its way on a hexagonal map. Its recorded directions reveal the endpoint and the furthest point of its trip.

## Part 1 — Problem
Find hex-grid distance after path.

### Proposed solution / implementation approach
Track cube coordinates and use max absolute coordinate.

Use three cube coordinates that sum to zero. A move increases one coordinate and decreases another. The largest absolute final coordinate is the shortest step count: each move changes that bound by at most one, and you can pair deficits with excesses until reaching the origin.

### Expected outcome
The route ne,ne,sw,sw ends zero steps from its start.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 3, 0, 2, 3, 1, 0.
  - Case 1: expected 3; actual 3
  - Case 2: expected 0; actual 0
  - Case 3: expected 2; actual 2
  - Case 4: expected 3; actual 3
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 3, 0, 2, 3, 1, 0.
  - Case 1: expected 3; actual 3
  - Case 2: expected 0; actual 0
  - Case 3: expected 2; actual 2
  - Case 4: expected 3; actual 3
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 3, 0, 2, 3, 1, 0.
  - Case 1: expected 3; actual 3
  - Case 2: expected 0; actual 0
  - Case 3: expected 2; actual 2
  - Case 4: expected 3; actual 3
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0

## Part 2 — Problem
Find furthest distance along path.

### Proposed solution / implementation approach
Update max cube distance after each move.

Calculate that distance after each move and keep the maximum. A route can return to its starting position without having stayed close to it.

### Expected outcome
The same route reaches a maximum distance of two steps.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 3, 2, 2, 3, 4, 1.
  - Case 1: expected 3; actual 3
  - Case 2: expected 2; actual 2
  - Case 3: expected 2; actual 2
  - Case 4: expected 3; actual 3
  - Case 5: expected 4; actual 4
  - Case 6: expected 1; actual 1
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 3, 2, 2, 3, 4, 1.
  - Case 1: expected 3; actual 3
  - Case 2: expected 2; actual 2
  - Case 3: expected 2; actual 2
  - Case 4: expected 3; actual 3
  - Case 5: expected 4; actual 4
  - Case 6: expected 1; actual 1
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 3, 2, 2, 3, 4, 1.
  - Case 1: expected 3; actual 3
  - Case 2: expected 2; actual 2
  - Case 3: expected 2; actual 2
  - Case 4: expected 3; actual 3
  - Case 5: expected 4; actual 4
  - Case 6: expected 1; actual 1

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
