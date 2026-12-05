# 2019 · Day 04: Secure Container

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/4

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A restricted access code hides among six-digit numbers. Two different interpretations of repeated digits narrow down the candidates.

## Part 1 — Problem
Count six-digit nondecreasing passwords with adjacent equal digits.

### Proposed solution / implementation approach
Enumerate range and inspect digit runs.

Scan only the six-digit intersection of the requested inclusive interval. Discard any number when a digit is smaller than its predecessor, then count it if any equal-digit run has length at least two.

### Expected outcome
The singleton range 111111–111111 contains 1 accepted code.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 1, 0, 0, 1, 1, 1, 0, 1, 0.
  - Case 1: expected 1; actual 1
  - Case 2: expected 0; actual 0
  - Case 3: expected 0; actual 0
  - Case 4: expected 1; actual 1
  - Case 5: expected 1; actual 1
  - Case 6: expected 1; actual 1
  - Case 7: expected 0; actual 0
  - Case 8: expected 1; actual 1
  - Case 9: expected 0; actual 0
- JavaScript: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 1, 0, 0, 1, 1, 1, 0, 1, 0.
  - Case 1: expected 1; actual 1
  - Case 2: expected 0; actual 0
  - Case 3: expected 0; actual 0
  - Case 4: expected 1; actual 1
  - Case 5: expected 1; actual 1
  - Case 6: expected 1; actual 1
  - Case 7: expected 0; actual 0
  - Case 8: expected 1; actual 1
  - Case 9: expected 0; actual 0
- C++: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 1, 0, 0, 1, 1, 1, 0, 1, 0.
  - Case 1: expected 1; actual 1
  - Case 2: expected 0; actual 0
  - Case 3: expected 0; actual 0
  - Case 4: expected 1; actual 1
  - Case 5: expected 1; actual 1
  - Case 6: expected 1; actual 1
  - Case 7: expected 0; actual 0
  - Case 8: expected 1; actual 1
  - Case 9: expected 0; actual 0

## Part 2 — Problem
Require a run of exactly two.

### Proposed solution / implementation approach
Group equal adjacent digits and check run length two.

Use the same ordering check, but count only candidates with at least one maximal run of exactly two equal digits. A larger run does not qualify by itself.

### Expected outcome
The singleton range 111122–111122 has 1 code; its pair of 2s is separate from the four 1s.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 0, 0, 0, 1, 0, 1, 0, 0, 0.
  - Case 1: expected 0; actual 0
  - Case 2: expected 0; actual 0
  - Case 3: expected 0; actual 0
  - Case 4: expected 1; actual 1
  - Case 5: expected 0; actual 0
  - Case 6: expected 1; actual 1
  - Case 7: expected 0; actual 0
  - Case 8: expected 0; actual 0
  - Case 9: expected 0; actual 0
- JavaScript: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 0, 0, 0, 1, 0, 1, 0, 0, 0.
  - Case 1: expected 0; actual 0
  - Case 2: expected 0; actual 0
  - Case 3: expected 0; actual 0
  - Case 4: expected 1; actual 1
  - Case 5: expected 0; actual 0
  - Case 6: expected 1; actual 1
  - Case 7: expected 0; actual 0
  - Case 8: expected 0; actual 0
  - Case 9: expected 0; actual 0
- C++: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 0, 0, 0, 1, 0, 1, 0, 0, 0.
  - Case 1: expected 0; actual 0
  - Case 2: expected 0; actual 0
  - Case 3: expected 0; actual 0
  - Case 4: expected 1; actual 1
  - Case 5: expected 0; actual 0
  - Case 6: expected 1; actual 1
  - Case 7: expected 0; actual 0
  - Case 8: expected 0; actual 0
  - Case 9: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
