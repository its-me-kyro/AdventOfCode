# 2021 · Day 24: Arithmetic Logic Unit

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/24

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The submarine computer accepts model numbers by running a small arithmetic program. Find the greatest and smallest nonzero-digit strings that leave the final register at zero.

## Part 1 — Problem
Find largest valid 14-digit model number.

### Proposed solution / implementation approach
Analyze repeated MONAD blocks as push/pop constraints on digit pairs; verify by interpreter.

Match every instruction of the regular input-block form and check the constants and balanced nesting before optimizing. Under those guards the important state is a base-26 stack. A valid pop must match the digit previously pushed, producing one offset equation per pair. Use the highest allowed earlier digit for each pair, then execute the complete ALU to verify final z = 0.

### Expected outcome
A synthetic two-block program constrains the second digit to two less than the first, so its largest accepted number is 97. A separate general ALU fixture requiring a two-digit sum divisible by three returns 99.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 97, 9697, 99, 3, 93, 99999999999999.
  - Case 1: expected 97; actual 97
  - Case 2: expected 9697; actual 9697
  - Case 3: expected 99; actual 99
  - Case 4: expected 3; actual 3
  - Case 5: expected 93; actual 93
  - Case 6: expected 99999999999999; actual 99999999999999
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 97, 9697, 99, 3, 93, 99999999999999.
  - Case 1: expected 97; actual 97
  - Case 2: expected 9697; actual 9697
  - Case 3: expected 99; actual 99
  - Case 4: expected 3; actual 3
  - Case 5: expected 93; actual 93
  - Case 6: expected 99999999999999; actual 99999999999999
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 97, 9697, 99, 3, 93, 99999999999999.
  - Case 1: expected 97; actual 97
  - Case 2: expected 9697; actual 9697
  - Case 3: expected 99; actual 99
  - Case 4: expected 3; actual 3
  - Case 5: expected 93; actual 93
  - Case 6: expected 99999999999999; actual 99999999999999

## Part 2 — Problem
Find smallest valid number.

### Proposed solution / implementation approach
Choose lexicographically smallest digits satisfying constraints and verify z=0.

The same pair constraints hold for the minimum. Choose the lowest allowed earlier digit for every pair. If the program does not match the recognized form, search digits in ascending order using the complete register vector as state. Reject invalid arithmetic paths and verify the resulting digits by re-executing the input program.

### Expected outcome
For that two-block program, the smallest accepted number is 31. The general two-digit sum fixture returns 12.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 31, 3141, 12, 2, 13, 11111111111111.
  - Case 1: expected 31; actual 31
  - Case 2: expected 3141; actual 3141
  - Case 3: expected 12; actual 12
  - Case 4: expected 2; actual 2
  - Case 5: expected 13; actual 13
  - Case 6: expected 11111111111111; actual 11111111111111
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 31, 3141, 12, 2, 13, 11111111111111.
  - Case 1: expected 31; actual 31
  - Case 2: expected 3141; actual 3141
  - Case 3: expected 12; actual 12
  - Case 4: expected 2; actual 2
  - Case 5: expected 13; actual 13
  - Case 6: expected 11111111111111; actual 11111111111111
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 31, 3141, 12, 2, 13, 11111111111111.
  - Case 1: expected 31; actual 31
  - Case 2: expected 3141; actual 3141
  - Case 3: expected 12; actual 12
  - Case 4: expected 2; actual 2
  - Case 5: expected 13; actual 13
  - Case 6: expected 11111111111111; actual 11111111111111

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
