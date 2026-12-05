# 2024 · Day 04: Ceres Search

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/4

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
At the Ceres station, a young elf invites the search party to help with a word puzzle. The first search finds a four-letter word in any direction; the next looks for crosses.

## Part 1 — Problem
Count XMAS occurrences in eight grid directions.

### Proposed solution / implementation approach
For each starting cell check four letters along each direction within bounds.

Start at each X and examine the next three cells along each of the eight cardinal and diagonal directions. Count an occurrence only if every required cell lies in bounds and spells the rest of XMAS. Each valid start and direction distinguishes an occurrence, even when letters overlap.

### Expected outcome
On the single row XMAS there is 1 occurrence.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 1, 0, 2, 1, 1, 0, 1, 0, 0, 0.
  - Case 1: expected 1; actual 1
  - Case 2: expected 0; actual 0
  - Case 3: expected 2; actual 2
  - Case 4: expected 1; actual 1
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
  - Case 7: expected 1; actual 1
  - Case 8: expected 0; actual 0
  - Case 9: expected 0; actual 0
  - Case 10: expected 0; actual 0
- JavaScript: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 1, 0, 2, 1, 1, 0, 1, 0, 0, 0.
  - Case 1: expected 1; actual 1
  - Case 2: expected 0; actual 0
  - Case 3: expected 2; actual 2
  - Case 4: expected 1; actual 1
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
  - Case 7: expected 1; actual 1
  - Case 8: expected 0; actual 0
  - Case 9: expected 0; actual 0
  - Case 10: expected 0; actual 0
- C++: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 1, 0, 2, 1, 1, 0, 1, 0, 0, 0.
  - Case 1: expected 1; actual 1
  - Case 2: expected 0; actual 0
  - Case 3: expected 2; actual 2
  - Case 4: expected 1; actual 1
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
  - Case 7: expected 1; actual 1
  - Case 8: expected 0; actual 0
  - Case 9: expected 0; actual 0
  - Case 10: expected 0; actual 0

## Part 2 — Problem
Count X-shaped MAS patterns.

### Proposed solution / implementation approach
For each A check both diagonal endpoint pairs contain M and S.

Inspect interior A cells. Each diagonal has two endpoints; the endpoint letters must be M and S, in either order, on both diagonals. That counts each cross once at its center.

### Expected outcome
On the three rows M.S / .A. / M.S there is 1 valid cross.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 0, 1, 1, 0, 0, 0, 0, 0, 0, 0.
  - Case 1: expected 0; actual 0
  - Case 2: expected 1; actual 1
  - Case 3: expected 1; actual 1
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 0; actual 0
  - Case 8: expected 0; actual 0
  - Case 9: expected 0; actual 0
  - Case 10: expected 0; actual 0
- JavaScript: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 0, 1, 1, 0, 0, 0, 0, 0, 0, 0.
  - Case 1: expected 0; actual 0
  - Case 2: expected 1; actual 1
  - Case 3: expected 1; actual 1
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 0; actual 0
  - Case 8: expected 0; actual 0
  - Case 9: expected 0; actual 0
  - Case 10: expected 0; actual 0
- C++: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 0, 1, 1, 0, 0, 0, 0, 0, 0, 0.
  - Case 1: expected 0; actual 0
  - Case 2: expected 1; actual 1
  - Case 3: expected 1; actual 1
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 0; actual 0
  - Case 8: expected 0; actual 0
  - Case 9: expected 0; actual 0
  - Case 10: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
