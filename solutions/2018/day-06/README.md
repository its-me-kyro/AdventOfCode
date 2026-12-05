# 2018 · Day 06: Chronal Coordinates

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/6

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The wrist device is trying to choose a destination from a set of map coordinates. The challenge compares straight-line grid travel distances to those landmarks.

## Part 1 — Problem
Find largest finite Manhattan Voronoi area.

### Proposed solution / implementation approach
Assign unique nearest point in bounding rectangle; discard owners touching boundary.

For each cell in the smallest coordinate rectangle containing all landmarks, count it only if it has exactly one nearest landmark. Any owner seen on the boundary is unbounded: moving straight out from that boundary adds the same distance for every landmark, preserving the unique winner. The largest other area is the answer.

### Expected outcome
The published six coordinates yield a largest finite area of 17. Translating all six into part-negative coordinates gives the same result.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 17, 17, 5, 0.
  - Case 1: expected 17; actual 17
  - Case 2: expected 17; actual 17
  - Case 3: expected 5; actual 5
  - Case 4: expected 0; actual 0
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 17, 17, 5, 0.
  - Case 1: expected 17; actual 17
  - Case 2: expected 17; actual 17
  - Case 3: expected 5; actual 5
  - Case 4: expected 0; actual 0
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 17, 17, 5, 0.
  - Case 1: expected 17; actual 17
  - Case 2: expected 17; actual 17
  - Case 3: expected 5; actual 5
  - Case 4: expected 0; actual 0

## Part 2 — Problem
Count cells whose sum of distances is below threshold.

### Proposed solution / implementation approach
Scan expanded bounding box with margin threshold/point count.

Outside an expanded map, the distances contributed by one axis already meet the threshold, so only search inside the safe bound. Total Manhattan distance splits into horizontal and vertical sums. Sort the vertical sums and, for each horizontal sum, binary-search how many vertical sums make the total strictly smaller than the limit.

### Expected outcome
The published coordinates with --threshold 32 yield 16 points. With only one seed at the origin and the default threshold 10,000, the integer diamond contains 199,980,001 points.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 16, 16, 25, 25, 199980001.
  - Case 1: expected 16; actual 16; arguments: --threshold 32
  - Case 2: expected 16; actual 16; arguments: --threshold 32
  - Case 3: expected 25; actual 25; arguments: --threshold 22
  - Case 4: expected 25; actual 25; arguments: --threshold 4
  - Case 5: expected 199980001; actual 199980001
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 16, 16, 25, 25, 199980001.
  - Case 1: expected 16; actual 16; arguments: --threshold 32
  - Case 2: expected 16; actual 16; arguments: --threshold 32
  - Case 3: expected 25; actual 25; arguments: --threshold 22
  - Case 4: expected 25; actual 25; arguments: --threshold 4
  - Case 5: expected 199980001; actual 199980001
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 16, 16, 25, 25, 199980001.
  - Case 1: expected 16; actual 16; arguments: --threshold 32
  - Case 2: expected 16; actual 16; arguments: --threshold 32
  - Case 3: expected 25; actual 25; arguments: --threshold 22
  - Case 4: expected 25; actual 25; arguments: --threshold 4
  - Case 5: expected 199980001; actual 199980001

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
