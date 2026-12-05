# 2021 · Day 03: Binary Diagnostic

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/3

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A submarine sends binary diagnostic reports. Determine the common bit pattern and then narrow the report to two individual ratings.

## Part 1 — Problem
Find gamma times epsilon.

### Proposed solution / implementation approach
Count column bits, build majority and complement bitstrings.

Count zeros and ones in each column. Form gamma from the more frequent bits and epsilon from their complements, then multiply the resulting integers.

### Expected outcome
The first reproducible fixture gives 198. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 198.
  - Case 1: expected 198; actual 198
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 198.
  - Case 1: expected 198; actual 198
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 198.
  - Case 1: expected 198; actual 198

## Part 2 — Problem
Find oxygen and CO2 ratings.

### Proposed solution / implementation approach
Filter candidates column by column with prescribed majority/minority tie rules.

Filter the surviving rows one column at a time. Oxygen keeps the more common bit, with one on a tie. CO₂ keeps the less common bit, with zero on a tie. Stop at one row per rating.

### Expected outcome
The first reproducible fixture gives 230. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 230.
  - Case 1: expected 230; actual 230
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 230.
  - Case 1: expected 230; actual 230
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 230.
  - Case 1: expected 230; actual 230

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
