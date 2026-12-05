# 2023 · Day 03: Gear Ratios

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/3

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
An engine diagram places numbers and symbols together on a grid. Find the marked part numbers and the symbols that qualify as gears.

## Part 1 — Problem
Sum numbers adjacent to any symbol.

### Proposed solution / implementation approach
Parse number spans and inspect their surrounding bounding rectangles.

Read horizontal runs of digits as whole numbers. Check the perimeter around each run; a non-dot, nondigit symbol anywhere in that perimeter makes the run count.

### Expected outcome
The first reproducible fixture gives 4361. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 4361.
  - Case 1: expected 4361; actual 4361
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 4361.
  - Case 1: expected 4361; actual 4361
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 4361.
  - Case 1: expected 4361; actual 4361

## Part 2 — Problem
Sum gear ratios for stars adjacent to exactly two numbers.

### Proposed solution / implementation approach
Map each star to distinct adjacent number IDs and multiply when count two.

Map each digit cell to its number ID. For a star, collect distinct neighboring number IDs so a multi-digit number is counted once. Multiply only when the set contains exactly two.

### Expected outcome
The first reproducible fixture gives 467835. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 467835.
  - Case 1: expected 467835; actual 467835
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 467835.
  - Case 1: expected 467835; actual 467835
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 467835.
  - Case 1: expected 467835; actual 467835

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
