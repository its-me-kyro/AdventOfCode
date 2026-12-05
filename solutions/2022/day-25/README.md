# 2022 · Day 25: Full of Hot Air

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/25

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Fuel quantities arrive in a number system whose digits can represent positive and negative values. Add the quantities and write the sum in that same system.

## Part 1 — Problem
Sum balanced base-five SNAFU numbers.

### Proposed solution / implementation approach
Decode digits 2,1,0,-1,-2; encode sum by repeated division with carry for remainders 3/4.

Treat each symbol as a coefficient from minus two through two, with powers of five as the place values. Add all numbers column by column. At each column, choose the representative from minus two through two that is congruent to the column total modulo five, then carry the exact quotient to the next column. This works for positive and negative sums without needing a fixed-width decimal value.

### Expected outcome
The published input sums to 2=-1=0. Two copies of the symbol = give -1 in SNAFU, representing decimal minus four.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 2=-1=0, -1, 0, 1-, 1========================================================================================================================, -2222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222.
  - Case 1: expected 2=-1=0; actual 2=-1=0
  - Case 2: expected -1; actual -1
  - Case 3: expected 0; actual 0
  - Case 4: expected 1-; actual 1-
  - Case 5: expected 1========================================================================================================================; actual 1========================================================================================================================
  - Case 6: expected -2222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222; actual -2222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 2=-1=0, -1, 0, 1-, 1========================================================================================================================, -2222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222.
  - Case 1: expected 2=-1=0; actual 2=-1=0
  - Case 2: expected -1; actual -1
  - Case 3: expected 0; actual 0
  - Case 4: expected 1-; actual 1-
  - Case 5: expected 1========================================================================================================================; actual 1========================================================================================================================
  - Case 6: expected -2222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222; actual -2222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 2=-1=0, -1, 0, 1-, 1========================================================================================================================, -2222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222.
  - Case 1: expected 2=-1=0; actual 2=-1=0
  - Case 2: expected -1; actual -1
  - Case 3: expected 0; actual 0
  - Case 4: expected 1-; actual 1-
  - Case 5: expected 1========================================================================================================================; actual 1========================================================================================================================
  - Case 6: expected -2222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222; actual -2222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222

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
