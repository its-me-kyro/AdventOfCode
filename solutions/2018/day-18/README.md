# 2018 · Day 18: Settlers of The North Pole

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/18

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The North Pole landscape evolves through interactions among open ground, trees, and lumberyards. The output summarizes how many wooded and industrial acres coexist.

## Part 1 — Problem
Find resource value after ten minutes.

### Proposed solution / implementation approach
Apply eight-neighbor state rules synchronously.

Create a new grid each minute using only the previous grid’s neighbor counts. Open acres gain trees at three wooded neighbors, wooded acres become yards at three neighboring yards, and a yard survives only beside both a yard and trees. Multiply counts of trees and yards after ten steps.

### Expected outcome
The public starting grid has resource value 1147 after ten minutes.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1147, 2, 8, 0.
  - Case 1: expected 1147; actual 1147
  - Case 2: expected 2; actual 2
  - Case 3: expected 8; actual 8
  - Case 4: expected 0; actual 0
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1147, 2, 8, 0.
  - Case 1: expected 1147; actual 1147
  - Case 2: expected 2; actual 2
  - Case 3: expected 8; actual 8
  - Case 4: expected 0; actual 0
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1147, 2, 8, 0.
  - Case 1: expected 1147; actual 1147
  - Case 2: expected 2; actual 2
  - Case 3: expected 8; actual 8
  - Case 4: expected 0; actual 0

## Part 2 — Problem
Find value after one billion minutes.

### Proposed solution / implementation approach
Detect repeated entire grid, jump by cycle length.

Track the first minute at which each whole grid was seen. Equal grids have equal futures, so skip whole cycles and apply the remaining steps. The shortcut depends on complete grid identity, not just a repeated resource value.

### Expected outcome
On that grid, an independently written set-based simulation with explicit history gives resource value 0 after a billion minutes.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 0, 2, 8, 0.
  - Case 1: expected 0; actual 0
  - Case 2: expected 2; actual 2
  - Case 3: expected 8; actual 8
  - Case 4: expected 0; actual 0
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 0, 2, 8, 0.
  - Case 1: expected 0; actual 0
  - Case 2: expected 2; actual 2
  - Case 3: expected 8; actual 8
  - Case 4: expected 0; actual 0
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 0, 2, 8, 0.
  - Case 1: expected 0; actual 0
  - Case 2: expected 2; actual 2
  - Case 3: expected 8; actual 8
  - Case 4: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
