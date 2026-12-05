# 2024 · Day 12: Garden Groups

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/12

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Elves growing different crops need a fence quote for each contiguous part of their garden.

## Part 1 — Problem
Sum region area times perimeter.

### Proposed solution / implementation approach
Flood-fill same-letter regions; count edges to outside region.

Flood-fill cells of the same plant with four-neighbor connectivity. Area is the number of cells in the flood fill. Each edge whose neighbor is out of bounds or a different plant contributes one unit of perimeter. Sum area times perimeter per region.

### Expected outcome
A three-by-three garden with eight A plots around a single B plot costs 132 at perimeter-based prices.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 4, 16, 132, 854, 60, 192, 176, 192, 216.
  - Case 1: expected 4; actual 4
  - Case 2: expected 16; actual 16
  - Case 3: expected 132; actual 132
  - Case 4: expected 854; actual 854
  - Case 5: expected 60; actual 60
  - Case 6: expected 192; actual 192
  - Case 7: expected 176; actual 176
  - Case 8: expected 192; actual 192
  - Case 9: expected 216; actual 216
- JavaScript: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 4, 16, 132, 854, 60, 192, 176, 192, 216.
  - Case 1: expected 4; actual 4
  - Case 2: expected 16; actual 16
  - Case 3: expected 132; actual 132
  - Case 4: expected 854; actual 854
  - Case 5: expected 60; actual 60
  - Case 6: expected 192; actual 192
  - Case 7: expected 176; actual 176
  - Case 8: expected 192; actual 192
  - Case 9: expected 216; actual 216
- C++: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 4, 16, 132, 854, 60, 192, 176, 192, 216.
  - Case 1: expected 4; actual 4
  - Case 2: expected 16; actual 16
  - Case 3: expected 132; actual 132
  - Case 4: expected 854; actual 854
  - Case 5: expected 60; actual 60
  - Case 6: expected 192; actual 192
  - Case 7: expected 176; actual 176
  - Case 8: expected 192; actual 192
  - Case 9: expected 216; actual 216

## Part 2 — Problem
Sum area times number of straight sides.

### Proposed solution / implementation approach
Count convex and concave corners per region cell; total corners equals sides.

Count straight sides through the corners of the boundary. At each cell corner, count one exterior corner if both face-neighbors are absent, or an interior corner if both are present and the diagonal cell is absent. This counts inner boundaries as well as outer ones and does not merge regions whose cells only touch diagonally.

### Expected outcome
The same garden costs 68 when priced by straight sides; the ring's inside and outside boundaries each have four sides.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 4, 16, 68, 414, 20, 156, 132, 140, 176.
  - Case 1: expected 4; actual 4
  - Case 2: expected 16; actual 16
  - Case 3: expected 68; actual 68
  - Case 4: expected 414; actual 414
  - Case 5: expected 20; actual 20
  - Case 6: expected 156; actual 156
  - Case 7: expected 132; actual 132
  - Case 8: expected 140; actual 140
  - Case 9: expected 176; actual 176
- JavaScript: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 4, 16, 68, 414, 20, 156, 132, 140, 176.
  - Case 1: expected 4; actual 4
  - Case 2: expected 16; actual 16
  - Case 3: expected 68; actual 68
  - Case 4: expected 414; actual 414
  - Case 5: expected 20; actual 20
  - Case 6: expected 156; actual 156
  - Case 7: expected 132; actual 132
  - Case 8: expected 140; actual 140
  - Case 9: expected 176; actual 176
- C++: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 4, 16, 68, 414, 20, 156, 132, 140, 176.
  - Case 1: expected 4; actual 4
  - Case 2: expected 16; actual 16
  - Case 3: expected 68; actual 68
  - Case 4: expected 414; actual 414
  - Case 5: expected 20; actual 20
  - Case 6: expected 156; actual 156
  - Case 7: expected 132; actual 132
  - Case 8: expected 140; actual 140
  - Case 9: expected 176; actual 176

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
