# 2025 · Day 12: Christmas Tree Farm

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2025/day/12

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Under the Christmas trees, elves need to fit oddly shaped presents into limited floor space. Decide which regions can accommodate every requested shape.

## Part 1 — Problem
Count regions that can pack requested quantities of polyomino presents.

### Proposed solution / implementation approach
Generate rotations/reflections and legal placements, solve nonoverlap packing by backtracking; use area bounds and sufficient block packing where valid.

Enumerate unique rotations and reflections of each shape. Reject regions with insufficient area, accept trivially packable nonoverlapping blocks, and otherwise search disjoint placement masks with exact backtracking.

### Expected outcome
The custom test with dominoes and square presents across four regions: 2. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2

## Part 2 — Problem
Complete event star requirement.

### Proposed solution / implementation approach
No second computational task.

### Expected outcome
Official event completion, not a numeric computation.

### Source code
Not applicable.

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
