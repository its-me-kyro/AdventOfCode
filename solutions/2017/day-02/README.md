# 2017 · Day 02: Corruption Checksum

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/2

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A spreadsheet needs a checksum. Each row contributes either its value range or a ratio from an exact division.

## Part 1 — Problem
Sum row max-minus-min.

### Proposed solution / implementation approach
Parse integer rows and subtract extrema.

Read each line as a separate row of integers and add its maximum minus minimum to the total.

### Expected outcome
The three-row range fixture yields checksum 18.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 18.
  - Case 1: expected 18; actual 18
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 18.
  - Case 1: expected 18; actual 18
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 18.
  - Case 1: expected 18; actual 18

## Part 2 — Problem
Sum each row's evenly divisible pair quotient.

### Proposed solution / implementation approach
Test distinct pairs in descending magnitude and add the exact quotient.

For each row, search for the pair where the larger value is exactly divisible by the smaller. Add that quotient rather than the range.

### Expected outcome
The three-row exact-division fixture yields checksum 9.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 9.
  - Case 1: expected 9; actual 9
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 9.
  - Case 1: expected 9; actual 9
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 9.
  - Case 1: expected 9; actual 9

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
