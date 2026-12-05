# 2022 · Day 15: Beacon Exclusion Zone

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/15

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A distress signal leads the expedition to a network of sensors. Each sensor reports its nearest beacon, which rules out other beacon locations in part of the grid.

## Part 1 — Problem
Count covered positions on target row excluding known beacons.

### Proposed solution / implementation approach
Intersect each Manhattan diamond with row, merge intervals and subtract known beacon positions.

Turn every sensor’s Manhattan-distance coverage on the target row into an inclusive interval. Merge overlapping or touching intervals, count their integer positions, and subtract the distinct known beacons on that row. A reported beacon inside several intervals is subtracted only once.

### Expected outcome
In the published sensor example, row 10 contains 26 positions that cannot hold another beacon.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 26, 7, 5, 0.
  - Case 1: expected 26; actual 26; arguments: --row 10
  - Case 2: expected 7; actual 7; arguments: --row 0
  - Case 3: expected 5; actual 5; arguments: --row 1
  - Case 4: expected 0; actual 0; arguments: --row 4
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 26, 7, 5, 0.
  - Case 1: expected 26; actual 26; arguments: --row 10
  - Case 2: expected 7; actual 7; arguments: --row 0
  - Case 3: expected 5; actual 5; arguments: --row 1
  - Case 4: expected 0; actual 0; arguments: --row 4
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 26, 7, 5, 0.
  - Case 1: expected 26; actual 26; arguments: --row 10
  - Case 2: expected 7; actual 7; arguments: --row 0
  - Case 3: expected 5; actual 5; arguments: --row 1
  - Case 4: expected 0; actual 0; arguments: --row 4

## Part 2 — Problem
Find unique uncovered coordinate in bounded region.

### Proposed solution / implementation approach
Intersect radius+1 perimeter lines and boundary edges, validate candidates against every sensor.

Sweep rows of the bounded search square. On each row, merge a chain of coverage from the left edge until it either reaches the right edge or exposes a gap. If a chain covers the entire row, its current boundary and overlap margins certify that several subsequent rows are also covered: each endpoint moves by at most one position per row. Skip only those certified rows, then return the uncovered coordinate’s tuning frequency.

### Expected outcome
With the example’s search bounded by 20 on both axes, the frequency is 56000011. An independently constructed default-size square with only its center uncovered gives 8000002000000.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 56000011, 16000004, 28000001, 8000002000000.
  - Case 1: expected 56000011; actual 56000011; arguments: --limit 20
  - Case 2: expected 16000004; actual 16000004; arguments: --limit 8
  - Case 3: expected 28000001; actual 28000001; arguments: --limit 13
  - Case 4: expected 8000002000000; actual 8000002000000
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 56000011, 16000004, 28000001, 8000002000000.
  - Case 1: expected 56000011; actual 56000011; arguments: --limit 20
  - Case 2: expected 16000004; actual 16000004; arguments: --limit 8
  - Case 3: expected 28000001; actual 28000001; arguments: --limit 13
  - Case 4: expected 8000002000000; actual 8000002000000
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 56000011, 16000004, 28000001, 8000002000000.
  - Case 1: expected 56000011; actual 56000011; arguments: --limit 20
  - Case 2: expected 16000004; actual 16000004; arguments: --limit 8
  - Case 3: expected 28000001; actual 28000001; arguments: --limit 13
  - Case 4: expected 8000002000000; actual 8000002000000

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
