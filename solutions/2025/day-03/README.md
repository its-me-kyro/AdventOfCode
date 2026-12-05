# 2025 · Day 03: Lobby

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2025/day/3

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
An electrical problem has disabled the elevators and escalator. Emergency battery banks can power the escalator if you choose their digits to maximize output.

## Part 1 — Problem
Find maximum two-digit joltage from each battery bank in order.

### Proposed solution / implementation approach
Choose largest possible first digit with at least one following digit; choose max suffix digit.

The first digit must leave at least one later battery. Select the largest feasible first digit, preferring its first occurrence, and then pick the largest digit to its right.

### Expected outcome
The four-bank example: 357. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 357.
  - Case 1: expected 357; actual 357
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 357.
  - Case 1: expected 357; actual 357
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 357.
  - Case 1: expected 357; actual 357

## Part 2 — Problem
Select twelve ordered digits instead.

### Proposed solution / implementation approach
Greedy choose largest available digit within window leaving enough digits for remaining selections; earliest ties preserve options.

For every output digit, only inspect positions that leave enough digits for the remaining slots. Choose the greatest digit in that window, breaking ties toward the earliest position.

### Expected outcome
The four-bank example: 3121910778619. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 3121910778619.
  - Case 1: expected 3121910778619; actual 3121910778619
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 3121910778619.
  - Case 1: expected 3121910778619; actual 3121910778619
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 3121910778619.
  - Case 1: expected 3121910778619; actual 3121910778619

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
