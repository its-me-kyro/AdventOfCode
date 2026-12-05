# 2023 · Day 11: Cosmic Expansion

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/11

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A telescope image records widely separated galaxies. Empty rows and columns expand, changing the shortest grid distance between every pair of galaxies.

## Part 1 — Problem
Sum pairwise distances after empty rows/cols expand.

### Proposed solution / implementation approach
Transform coordinates by prefix count of empty rows/columns, sum Manhattan distances.

Collect galaxy coordinates without building an enlarged image. For each axis, expand the gaps between occupied coordinates by a factor of two for each empty coordinate. Add the pairwise differences of the resulting positions on the two axes.

### Expected outcome
With expansion factor two, the public galaxy map totals 374.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 374, 26, 3, 0, 0, 24, 3.
  - Case 1: expected 374; actual 374
  - Case 2: expected 26; actual 26
  - Case 3: expected 3; actual 3
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
  - Case 6: expected 24; actual 24
  - Case 7: expected 3; actual 3; arguments: --factor 1
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 374, 26, 3, 0, 0, 24, 3.
  - Case 1: expected 374; actual 374
  - Case 2: expected 26; actual 26
  - Case 3: expected 3; actual 3
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
  - Case 6: expected 24; actual 24
  - Case 7: expected 3; actual 3; arguments: --factor 1
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 374, 26, 3, 0, 0, 24, 3.
  - Case 1: expected 374; actual 374
  - Case 2: expected 26; actual 26
  - Case 3: expected 3; actual 3
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
  - Case 6: expected 24; actual 24
  - Case 7: expected 3; actual 3; arguments: --factor 1

## Part 2 — Problem
Use expansion factor one million.

### Proposed solution / implementation approach
Parameterize factor and use sorted coordinate prefix sums for efficiency.

Apply the same calculation with one million in place of two. You can compute a sorted axis sum with prefix sums or charge each gap once for each pair separated by it, avoiding both a million-fold grid and a quadratic pair scan.

### Expected outcome
The same fixture gives 82,000,210 at the default factor of one million, 1,030 at factor ten, and 8,410 at factor one hundred.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 82000210, 1030, 8410, 10000006, 1000001, 0, 0, 8000008, 20000000000000001.
  - Case 1: expected 82000210; actual 82000210
  - Case 2: expected 1030; actual 1030; arguments: --factor 10
  - Case 3: expected 8410; actual 8410; arguments: --factor 100
  - Case 4: expected 10000006; actual 10000006
  - Case 5: expected 1000001; actual 1000001
  - Case 6: expected 0; actual 0
  - Case 7: expected 0; actual 0
  - Case 8: expected 8000008; actual 8000008
  - Case 9: expected 20000000000000001; actual 20000000000000001; arguments: --factor 10000000000000000
- JavaScript: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 82000210, 1030, 8410, 10000006, 1000001, 0, 0, 8000008, 20000000000000001.
  - Case 1: expected 82000210; actual 82000210
  - Case 2: expected 1030; actual 1030; arguments: --factor 10
  - Case 3: expected 8410; actual 8410; arguments: --factor 100
  - Case 4: expected 10000006; actual 10000006
  - Case 5: expected 1000001; actual 1000001
  - Case 6: expected 0; actual 0
  - Case 7: expected 0; actual 0
  - Case 8: expected 8000008; actual 8000008
  - Case 9: expected 20000000000000001; actual 20000000000000001; arguments: --factor 10000000000000000
- C++: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 82000210, 1030, 8410, 10000006, 1000001, 0, 0, 8000008, 20000000000000001.
  - Case 1: expected 82000210; actual 82000210
  - Case 2: expected 1030; actual 1030; arguments: --factor 10
  - Case 3: expected 8410; actual 8410; arguments: --factor 100
  - Case 4: expected 10000006; actual 10000006
  - Case 5: expected 1000001; actual 1000001
  - Case 6: expected 0; actual 0
  - Case 7: expected 0; actual 0
  - Case 8: expected 8000008; actual 8000008
  - Case 9: expected 20000000000000001; actual 20000000000000001; arguments: --factor 10000000000000000

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
