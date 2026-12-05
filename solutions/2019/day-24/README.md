# 2019 · Day 24: Planet of Discord

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/24

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Bugs spread inside a small grid. First track the behavior of a single grid, then account for copies of that grid nested inside its center.

## Part 1 — Problem
Find biodiversity of first repeated bug grid.

### Proposed solution / implementation approach
Simulate cellular rules using bitmask, detect repeat and return mask.

Store the 25 cells as a bitmask. Update all cells at once using their four side-neighbors and keep a set of the masks already seen. The first repeating mask is also its biodiversity rating because cell indices correspond directly to powers of two.

### Expected outcome
The published five-by-five example first repeats at biodiversity rating 2129920.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2129920, 0.
  - Case 1: expected 2129920; actual 2129920
  - Case 2: expected 0; actual 0
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2129920, 0.
  - Case 1: expected 2129920; actual 2129920
  - Case 2: expected 0; actual 0
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2129920, 0.
  - Case 1: expected 2129920; actual 2129920
  - Case 2: expected 0; actual 0

## Part 2 — Problem
Count bugs after 200 recursive minutes.

### Proposed solution / implementation approach
Maintain sparse depth-indexed grids with cross-level adjacency and excluded center.

Track occupied cells as depth, row, and column triples. A step through the center sees five cells on the matching edge of the inner level; a step beyond an edge sees one cell beside the center of the outer level. Accumulate neighbor counts from occupied cells, never populate the center, and repeat for 200 minutes by default.

### Expected outcome
The published starting grid contains 99 bugs after ten recursive minutes.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 99, 0, 3, 16, 31, 93, 1922.
  - Case 1: expected 99; actual 99; arguments: --minutes 10
  - Case 2: expected 0; actual 0
  - Case 3: expected 3; actual 3; arguments: --minutes 0
  - Case 4: expected 16; actual 16; arguments: --minutes 1
  - Case 5: expected 31; actual 31; arguments: --minutes 2
  - Case 6: expected 93; actual 93; arguments: --minutes 10
  - Case 7: expected 1922; actual 1922
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 99, 0, 3, 16, 31, 93, 1922.
  - Case 1: expected 99; actual 99; arguments: --minutes 10
  - Case 2: expected 0; actual 0
  - Case 3: expected 3; actual 3; arguments: --minutes 0
  - Case 4: expected 16; actual 16; arguments: --minutes 1
  - Case 5: expected 31; actual 31; arguments: --minutes 2
  - Case 6: expected 93; actual 93; arguments: --minutes 10
  - Case 7: expected 1922; actual 1922
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 99, 0, 3, 16, 31, 93, 1922.
  - Case 1: expected 99; actual 99; arguments: --minutes 10
  - Case 2: expected 0; actual 0
  - Case 3: expected 3; actual 3; arguments: --minutes 0
  - Case 4: expected 16; actual 16; arguments: --minutes 1
  - Case 5: expected 31; actual 31; arguments: --minutes 2
  - Case 6: expected 93; actual 93; arguments: --minutes 10
  - Case 7: expected 1922; actual 1922

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
