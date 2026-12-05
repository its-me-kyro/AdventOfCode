# 2020 · Day 02: Password Philosophy

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/2

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
At a stop along the journey, one password database uses shop-specific rules. The same two policy numbers can describe either how often a letter occurs or where to look for it.

## Part 1 — Problem
Count passwords satisfying character count bounds.

### Proposed solution / implementation approach
Parse min-max letter and count occurrences.

Extract the lower bound, upper bound, required letter, and password from each line. Count occurrences of that letter and include the password when the count lies within both inclusive bounds.

### Expected outcome
In the three-line sample, the first and third passwords pass the count rule. Result: 2.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2

## Part 2 — Problem
Require exactly one specified position to match.

### Proposed solution / implementation approach
XOR comparisons at one-based indices.

Treat the policy numbers as one-based positions. Compare each position to the required letter and accept exactly one match. A password with the letter in both positions fails just like one with neither.

### Expected outcome
With the position rule, only the first password passes: a matches position 1 but not position 3 in abcde. Result: 1.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1.
  - Case 1: expected 1; actual 1
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1.
  - Case 1: expected 1; actual 1
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1.
  - Case 1: expected 1; actual 1

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
