# 2016 · Day 20: Firewall Rules

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/20

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A firewall provides a scrambled list of blocked numeric address ranges. The goal is to summarize which integers are outside those ranges.

## Part 1 — Problem
Find lowest IP not covered by blocked intervals.

### Proposed solution / implementation approach
Sort and merge overlapping/adjacent ranges, then find first gap.

Sort inclusive intervals by their start. Keep a cursor immediately after the covered prefix. If a range begins beyond the cursor, the cursor is the first available address. Otherwise extend the prefix using the larger of the current cursor and the interval end plus one.

### Expected outcome
For ranges 5–8, 0–2 and 4–7 with --max 9, the first allowed index is 3.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 3, 16, 4294967295, 0, 0.
  - Case 1: expected 3; actual 3; arguments: --max 9
  - Case 2: expected 16; actual 16; arguments: --max 19
  - Case 3: expected 4294967295; actual 4294967295
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 3, 16, 4294967295, 0, 0.
  - Case 1: expected 3; actual 3; arguments: --max 9
  - Case 2: expected 16; actual 16; arguments: --max 19
  - Case 3: expected 4294967295; actual 4294967295
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 3, 16, 4294967295, 0, 0.
  - Case 1: expected 3; actual 3; arguments: --max 9
  - Case 2: expected 16; actual 16; arguments: --max 19
  - Case 3: expected 4294967295; actual 4294967295
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0

## Part 2 — Problem
Count allowed 32-bit addresses.

### Proposed solution / implementation approach
Subtract merged inclusive interval lengths from 2^32.

Count each uncovered gap as the difference between the next interval's start and the cursor, then add any suffix through the maximum address. A range that ends at 4294967295 advances the cursor to 4294967296, so use arithmetic wide enough for that one-past-the-end value.

### Expected outcome
The same list with --max 9 leaves addresses 3 and 9, so the count is 2.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 2, 2, 1, 4294967295, 4294967296, 0.
  - Case 1: expected 2; actual 2; arguments: --max 9
  - Case 2: expected 2; actual 2; arguments: --max 19
  - Case 3: expected 1; actual 1
  - Case 4: expected 4294967295; actual 4294967295
  - Case 5: expected 4294967296; actual 4294967296
  - Case 6: expected 0; actual 0
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 2, 2, 1, 4294967295, 4294967296, 0.
  - Case 1: expected 2; actual 2; arguments: --max 9
  - Case 2: expected 2; actual 2; arguments: --max 19
  - Case 3: expected 1; actual 1
  - Case 4: expected 4294967295; actual 4294967295
  - Case 5: expected 4294967296; actual 4294967296
  - Case 6: expected 0; actual 0
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 2, 2, 1, 4294967295, 4294967296, 0.
  - Case 1: expected 2; actual 2; arguments: --max 9
  - Case 2: expected 2; actual 2; arguments: --max 19
  - Case 3: expected 1; actual 1
  - Case 4: expected 4294967295; actual 4294967295
  - Case 5: expected 4294967296; actual 4294967296
  - Case 6: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
