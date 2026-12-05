# 2017 · Day 01: Inverse Captcha

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/1

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A circular string of digits acts as a captcha. The match rule changes depending on how far around the circle you compare.

## Original note from uploaded project
Sum digits that match the next digit, then digits that match the one halfway around.

## Part 1 — Problem
Sum circular digits matching their successor.

### Proposed solution / implementation approach
Compare each digit to index (i+1)%n.

Pair every digit with the next digit, comparing the last one with the first. Sum the digit values at matching positions.

### Expected outcome
1212 has no adjacent equal digits, so the sum is 0.

### Source code
- [Python](part-1/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 0.
  - Case 1: expected 0; actual 0
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 0.
  - Case 1: expected 0; actual 0
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 0.
  - Case 1: expected 0; actual 0

## Part 2 — Problem
Match halfway-around digit instead.

### Proposed solution / implementation approach
Use offset n/2 in the same circular comparison.

Pair each digit with the digit exactly half a circle away. A modular index gives the corresponding digit even when the offset wraps.

### Expected outcome
Every digit in 1212 matches the digit halfway around the circle, giving 6.

### Source code
- [Python](part-2/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 6.
  - Case 1: expected 6; actual 6
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 6.
  - Case 1: expected 6; actual 6
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 6.
  - Case 1: expected 6; actual 6

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
