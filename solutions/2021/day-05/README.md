# 2021 · Day 05: Hydrothermal Venture

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/5

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The undersea route passes through vents that form straight lines. Charting where several lines overlap lets the crew spot higher-traffic points before proceeding.

## Part 1 — Problem
Count overlaps of horizontal/vertical segments.

### Proposed solution / implementation approach
Enumerate inclusive integer points and count frequency.

Skip segments whose horizontal and vertical coordinates both change. For the others, take the sign of each coordinate difference and visit all grid points from the first endpoint through the second, inclusive. Increment sparse counters and count the points visited at least twice.

### Expected outcome
The ten-line example has 5 overlapping points using only horizontal and vertical lines.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 5, 2, 3, 1, 1, 0.
  - Case 1: expected 5; actual 5
  - Case 2: expected 2; actual 2
  - Case 3: expected 3; actual 3
  - Case 4: expected 1; actual 1
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 5, 2, 3, 1, 1, 0.
  - Case 1: expected 5; actual 5
  - Case 2: expected 2; actual 2
  - Case 3: expected 3; actual 3
  - Case 4: expected 1; actual 1
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 5, 2, 3, 1, 1, 0.
  - Case 1: expected 5; actual 5
  - Case 2: expected 2; actual 2
  - Case 3: expected 3; actual 3
  - Case 4: expected 1; actual 1
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0

## Part 2 — Problem
Include 45-degree diagonals.

### Proposed solution / implementation approach
Step both coordinates by their signs for each segment.

Include diagonal segments that change the two coordinates by equal absolute amounts. Their signed unit steps visit each diagonal lattice point exactly once. The same counter handles reversed segments and zero-length segments without special geometry.

### Expected outcome
The same example has 12 overlapping points after the 45-degree diagonals are included.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 12, 4, 3, 6, 3, 1.
  - Case 1: expected 12; actual 12
  - Case 2: expected 4; actual 4
  - Case 3: expected 3; actual 3
  - Case 4: expected 6; actual 6
  - Case 5: expected 3; actual 3
  - Case 6: expected 1; actual 1
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 12, 4, 3, 6, 3, 1.
  - Case 1: expected 12; actual 12
  - Case 2: expected 4; actual 4
  - Case 3: expected 3; actual 3
  - Case 4: expected 6; actual 6
  - Case 5: expected 3; actual 3
  - Case 6: expected 1; actual 1
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 12, 4, 3, 6, 3, 1.
  - Case 1: expected 12; actual 12
  - Case 2: expected 4; actual 4
  - Case 3: expected 3; actual 3
  - Case 4: expected 6; actual 6
  - Case 5: expected 3; actual 3
  - Case 6: expected 1; actual 1

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
