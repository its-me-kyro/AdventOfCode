# 2021 · Day 09: Smoke Basin

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/9

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A grid of depths charts the terrain below the submarine. Low spots provide risk scores and mark the bottoms of the basins that the crew wants to compare.

## Part 1 — Problem
Sum low-point risk levels.

### Proposed solution / implementation approach
Compare each cell with orthogonal neighbors.

For every cell compare its height with each existing orthogonal neighbor. If it is strictly lower than all of them, add one plus its height to the risk total. Edge cells simply have fewer neighbors.

### Expected outcome
The five-row example has a total risk of 15.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 15, 4, 5, 4, 10.
  - Case 1: expected 15; actual 15
  - Case 2: expected 4; actual 4
  - Case 3: expected 5; actual 5
  - Case 4: expected 4; actual 4
  - Case 5: expected 10; actual 10
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 15, 4, 5, 4, 10.
  - Case 1: expected 15; actual 15
  - Case 2: expected 4; actual 4
  - Case 3: expected 5; actual 5
  - Case 4: expected 4; actual 4
  - Case 5: expected 10; actual 10
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 15, 4, 5, 4, 10.
  - Case 1: expected 15; actual 15
  - Case 2: expected 4; actual 4
  - Case 3: expected 5; actual 5
  - Case 4: expected 4; actual 4
  - Case 5: expected 10; actual 10

## Part 2 — Problem
Multiply three largest basin sizes.

### Proposed solution / implementation approach
Flood-fill connected non-nine cells under puzzle basin assumptions.

Treat height-nine tiles as walls and flood-fill each orthogonally connected component of remaining cells. Within the intended puzzle domain, each such region represents a single basin; the implementation checks that the region has exactly one strict low and rejects ambiguous input rather than choosing an arbitrary basin. Multiply the three largest component sizes.

### Expected outcome
Its three largest basins have sizes 14, 9, and 9, yielding 1134.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1134, 60, 1, 16.
  - Case 1: expected 1134; actual 1134
  - Case 2: expected 60; actual 60
  - Case 3: expected 1; actual 1
  - Case 4: expected 16; actual 16
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1134, 60, 1, 16.
  - Case 1: expected 1134; actual 1134
  - Case 2: expected 60; actual 60
  - Case 3: expected 1; actual 1
  - Case 4: expected 16; actual 16
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1134, 60, 1, 16.
  - Case 1: expected 1134; actual 1134
  - Case 2: expected 60; actual 60
  - Case 3: expected 1; actual 1
  - Case 4: expected 16; actual 16

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
