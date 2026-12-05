# 2021 · Day 19: Beacon Scanner

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/19

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Scanner readings list beacons in local coordinate systems. Shared landmarks let the crew assemble a single three-dimensional map and locate the scanners themselves.

## Part 1 — Problem
Count unique beacons after aligning scanners.

### Proposed solution / implementation approach
Try 24 proper rotations, vote on translation for overlapping beacon pairs, accept 12 matches and merge.

Generate the 24 right-handed rotations by permuting axes and keeping sign combinations with positive determinant. For each rotation, count offsets between pairs of readings. Twelve matches at the same offset fix the transform; propagate successful alignments through the overlap graph and union the readings in scanner-zero coordinates.

### Expected outcome
The independently generated three-scanner chain contains 28 distinct beacons.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 2, 28, 16, 16, 16.
  - Case 1: expected 2; actual 2
  - Case 2: expected 28; actual 28
  - Case 3: expected 16; actual 16
  - Case 4: expected 16; actual 16
  - Case 5: expected 16; actual 16
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 2, 28, 16, 16, 16.
  - Case 1: expected 2; actual 2
  - Case 2: expected 28; actual 28
  - Case 3: expected 16; actual 16
  - Case 4: expected 16; actual 16
  - Case 5: expected 16; actual 16
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 2, 28, 16, 16, 16.
  - Case 1: expected 2; actual 2
  - Case 2: expected 28; actual 28
  - Case 3: expected 16; actual 16
  - Case 4: expected 16; actual 16
  - Case 5: expected 16; actual 16

## Part 2 — Problem
Find largest Manhattan distance between scanner positions.

### Proposed solution / implementation approach
Compare aligned scanner translations pairwise.

Record the translated origin of each aligned scanner. Compare every pair of origins using the sum of absolute coordinate differences and retain the largest distance.

### Expected outcome
The same chain places the furthest pair of scanner origins 615 Manhattan units apart.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 0, 615, 59, 80, 101.
  - Case 1: expected 0; actual 0
  - Case 2: expected 615; actual 615
  - Case 3: expected 59; actual 59
  - Case 4: expected 80; actual 80
  - Case 5: expected 101; actual 101
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 0, 615, 59, 80, 101.
  - Case 1: expected 0; actual 0
  - Case 2: expected 615; actual 615
  - Case 3: expected 59; actual 59
  - Case 4: expected 80; actual 80
  - Case 5: expected 101; actual 101
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 0, 615, 59, 80, 101.
  - Case 1: expected 0; actual 0
  - Case 2: expected 615; actual 615
  - Case 3: expected 59; actual 59
  - Case 4: expected 80; actual 80
  - Case 5: expected 101; actual 101

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
