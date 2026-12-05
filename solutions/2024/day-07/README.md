# 2024 · Day 07: Bridge Repair

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/7

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The party checks calibration lines with missing operators. Each line has a target number and a sequence whose order must stay fixed.

## Part 1 — Problem
Sum targets reachable with left-to-right addition/multiplication.

### Proposed solution / implementation approach
DFS or DP over index and accumulator, respecting order.

Work backward from the target. A final addition can be undone by subtracting the last operand; a final multiplication by a nonzero operand can be undone only when the division is exact. A final multiplication by zero can produce zero from any evaluable prefix. Memoize repeated states.

### Expected outcome
The custom zero-reset and left-to-right batch sums valid targets to 63 without concatenation.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 63, 36893488147419103230, 39, 29, 73, 12, 15, 23, 22, 13.
  - Case 1: expected 63; actual 63
  - Case 2: expected 36893488147419103230; actual 36893488147419103230
  - Case 3: expected 39; actual 39
  - Case 4: expected 29; actual 29
  - Case 5: expected 73; actual 73
  - Case 6: expected 12; actual 12
  - Case 7: expected 15; actual 15
  - Case 8: expected 23; actual 23
  - Case 9: expected 22; actual 22
  - Case 10: expected 13; actual 13
- JavaScript: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 63, 36893488147419103230, 39, 29, 73, 12, 15, 23, 22, 13.
  - Case 1: expected 63; actual 63
  - Case 2: expected 36893488147419103230; actual 36893488147419103230
  - Case 3: expected 39; actual 39
  - Case 4: expected 29; actual 29
  - Case 5: expected 73; actual 73
  - Case 6: expected 12; actual 12
  - Case 7: expected 15; actual 15
  - Case 8: expected 23; actual 23
  - Case 9: expected 22; actual 22
  - Case 10: expected 13; actual 13
- C++: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 63, 36893488147419103230, 39, 29, 73, 12, 15, 23, 22, 13.
  - Case 1: expected 63; actual 63
  - Case 2: expected 36893488147419103230; actual 36893488147419103230
  - Case 3: expected 39; actual 39
  - Case 4: expected 29; actual 29
  - Case 5: expected 73; actual 73
  - Case 6: expected 12; actual 12
  - Case 7: expected 15; actual 15
  - Case 8: expected 23; actual 23
  - Case 9: expected 22; actual 22
  - Case 10: expected 13; actual 13

## Part 2 — Problem
Allow concatenation.

### Proposed solution / implementation approach
Add decimal concatenation transition and memoize states.

Also try reversing concatenation: the target must end in the last operand's decimal digits, and stripping exactly that suffix recovers the prefix value. Processing the operators backward preserves left-to-right evaluation and avoids most large intermediates.

### Expected outcome
The same batch sums to 960 when concatenation is allowed.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 960, 46116860184273879038, 1829, 101, 73, 99, 9364, 263, 468, 13.
  - Case 1: expected 960; actual 960
  - Case 2: expected 46116860184273879038; actual 46116860184273879038
  - Case 3: expected 1829; actual 1829
  - Case 4: expected 101; actual 101
  - Case 5: expected 73; actual 73
  - Case 6: expected 99; actual 99
  - Case 7: expected 9364; actual 9364
  - Case 8: expected 263; actual 263
  - Case 9: expected 468; actual 468
  - Case 10: expected 13; actual 13
- JavaScript: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 960, 46116860184273879038, 1829, 101, 73, 99, 9364, 263, 468, 13.
  - Case 1: expected 960; actual 960
  - Case 2: expected 46116860184273879038; actual 46116860184273879038
  - Case 3: expected 1829; actual 1829
  - Case 4: expected 101; actual 101
  - Case 5: expected 73; actual 73
  - Case 6: expected 99; actual 99
  - Case 7: expected 9364; actual 9364
  - Case 8: expected 263; actual 263
  - Case 9: expected 468; actual 468
  - Case 10: expected 13; actual 13
- C++: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 960, 46116860184273879038, 1829, 101, 73, 99, 9364, 263, 468, 13.
  - Case 1: expected 960; actual 960
  - Case 2: expected 46116860184273879038; actual 46116860184273879038
  - Case 3: expected 1829; actual 1829
  - Case 4: expected 101; actual 101
  - Case 5: expected 73; actual 73
  - Case 6: expected 99; actual 99
  - Case 7: expected 9364; actual 9364
  - Case 8: expected 263; actual 263
  - Case 9: expected 468; actual 468
  - Case 10: expected 13; actual 13

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
