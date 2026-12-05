# 2021 · Day 25: Sea Cucumber

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/25

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Two groups of sea cucumbers travel in different directions on a grid whose edges wrap around. The submarine can cross the area once a full step leaves everyone in place.

## Part 1 — Problem
Find first step with no movement.

### Proposed solution / implementation approach
Simulate east moves synchronously then south moves, wrapping boundaries.

Use separate old and next snapshots for each herd. Decide all eastward moves from the current grid, then decide all southward moves from the resulting grid. Positions wrap at the edges. Count full turns from one and stop on the first turn in which neither herd moves.

### Expected outcome
The published grid first becomes stationary on step 58. A synthetic grid with an eastward wrap and a subsequent southward move first stops on step 2.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 58, 1, 1, 2.
  - Case 1: expected 58; actual 58
  - Case 2: expected 1; actual 1
  - Case 3: expected 1; actual 1
  - Case 4: expected 2; actual 2
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 58, 1, 1, 2.
  - Case 1: expected 58; actual 58
  - Case 2: expected 1; actual 1
  - Case 3: expected 1; actual 1
  - Case 4: expected 2; actual 2
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 58, 1, 1, 2.
  - Case 1: expected 58; actual 58
  - Case 2: expected 1; actual 1
  - Case 3: expected 1; actual 1
  - Case 4: expected 2; actual 2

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
