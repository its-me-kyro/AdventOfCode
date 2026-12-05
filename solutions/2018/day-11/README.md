# 2018 · Day 11: Chronal Charge

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/11

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A device reports weak power in its fuel-cell grid. The grid serial determines the charge of each cell, and the task is to locate the strongest square.

## Part 1 — Problem
Find 3x3 square with greatest power.

### Proposed solution / implementation approach
Compute cell power and summed-area table, scan squares.

Compute each cell's power from its one-based coordinates and serial, extracting the hundreds digit and subtracting five. A summed-area table evaluates any 3 by 3 total with four lookups, so every valid top-left position can be compared.

### Expected outcome
Grid serial 18 has top-left coordinate 33,45 for its strongest 3 by 3 square.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 33,45, 21,61.
  - Case 1: expected 33,45; actual 33,45
  - Case 2: expected 21,61; actual 21,61
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 33,45, 21,61.
  - Case 1: expected 33,45; actual 33,45
  - Case 2: expected 21,61; actual 21,61
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 33,45, 21,61.
  - Case 1: expected 33,45; actual 33,45
  - Case 2: expected 21,61; actual 21,61

## Part 2 — Problem
Find best square of any size.

### Proposed solution / implementation approach
Use constant-time rectangle sums for all sizes and positions.

Use the same table, but also vary the square size from one to 300. For each size, inspect only positions where the whole square fits. Report x, y, and size for the highest total.

### Expected outcome
Grid serial 18 has strongest square 90,269,16 when all sizes are allowed.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 90,269,16, 232,251,12.
  - Case 1: expected 90,269,16; actual 90,269,16
  - Case 2: expected 232,251,12; actual 232,251,12
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 90,269,16, 232,251,12.
  - Case 1: expected 90,269,16; actual 90,269,16
  - Case 2: expected 232,251,12; actual 232,251,12
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 90,269,16, 232,251,12.
  - Case 1: expected 90,269,16; actual 90,269,16
  - Case 2: expected 232,251,12; actual 232,251,12

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
