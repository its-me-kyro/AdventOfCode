# 2020 · Day 25: Combo Breaker

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/25

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Two devices report values produced by a small modular-arithmetic puzzle. Reconstruct their common result without access to either device's hidden iteration count.

## Part 1 — Problem
Derive shared encryption key.

### Proposed solution / implementation approach
Find discrete logarithm of public key base seven mod 20201227, then modular exponentiate other key.

Find an iteration count that generates one reported value from the puzzle's base using modular multiplication. The Python solver uses a baby-step/giant-step table to avoid visiting every exponent. Raise the other reported value to that count modulo the same divisor to obtain the shared result.

### Expected outcome
The example public values 5764801 and 17807724 yield 14897079.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 14897079.
  - Case 1: expected 14897079; actual 14897079
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 14897079.
  - Case 1: expected 14897079; actual 14897079
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 14897079.
  - Case 1: expected 14897079; actual 14897079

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
