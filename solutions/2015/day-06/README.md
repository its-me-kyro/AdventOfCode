# 2015 · Day 06: Probably a Fire Hazard

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/6

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Santa wants to outdo his neighbors with a large light display. His instructions turn rectangular groups of lights on or off, or toggle them.

## Part 1 — Problem
Count lit bulbs after rectangle commands.

### Proposed solution / implementation approach
Apply on/off/toggle to a 1000 by 1000 Boolean grid.

Start with every cell off in a 1,000×1,000 grid. For each command, visit the rectangle including both boundary coordinates. An on command sets a cell to 1, an off command sets it to 0, and toggle flips it. The order matters where rectangles overlap. Sum the final cells to get the number still lit.

### Expected outcome
Turn on the whole grid, toggle the first row, then turn off the central four cells → 998,996 lights on.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 998996, 3.
  - Case 1: expected 998996; actual 998996
  - Case 2: expected 3; actual 3
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 998996, 3.
  - Case 1: expected 998996; actual 998996
  - Case 2: expected 3; actual 3
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 998996, 3.
  - Case 1: expected 998996; actual 998996
  - Case 2: expected 3; actual 3

## Part 2 — Problem
Sum brightness under increment/decrement/toggle rules.

### Proposed solution / implementation approach
Use integer cells, clamp off to zero, and add two for toggle.

Use numbers instead of Boolean states. An on command adds 1, a toggle adds 2, and an off command subtracts 1 only if the current value is positive. Apply the same inclusive rectangles in order. Summing the final cell values gives the total brightness; a light can contribute more than 1.

### Expected outcome
Turn on the whole grid, toggle the first row, then dim the central four cells → 1,001,996 total brightness.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1001996, 7.
  - Case 1: expected 1001996; actual 1001996
  - Case 2: expected 7; actual 7
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1001996, 7.
  - Case 1: expected 1001996; actual 1001996
  - Case 2: expected 7; actual 7
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1001996, 7.
  - Case 1: expected 1001996; actual 1001996
  - Case 2: expected 7; actual 7

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
