# 2018 · Day 05: Alchemical Reduction

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/5

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The prototype suit is built from a long, reactive material. Neighboring units can cancel if they are opposite versions of the same type.

## Part 1 — Problem
Find remaining polymer length.

### Proposed solution / implementation approach
Use stack; annihilate adjacent same letter opposite case.

Keep a stack of the already reduced prefix. For each new unit, pop a matching unit of opposite case from the top, or push the unit otherwise. This accounts for newly adjacent pairs without rescanning the string.

### Expected outcome
On the published example polymer, ten units survive. The custom polymer abBA reduces to length zero in two successive reactions.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 10, 0, 4, 10, 1, 0.
  - Case 1: expected 10; actual 10
  - Case 2: expected 0; actual 0
  - Case 3: expected 4; actual 4
  - Case 4: expected 10; actual 10
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 10, 0, 4, 10, 1, 0.
  - Case 1: expected 10; actual 10
  - Case 2: expected 0; actual 0
  - Case 3: expected 4; actual 4
  - Case 4: expected 10; actual 10
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 10, 0, 4, 10, 1, 0.
  - Case 1: expected 10; actual 10
  - Case 2: expected 0; actual 0
  - Case 3: expected 4; actual 4
  - Case 4: expected 10; actual 10
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0

## Part 2 — Problem
Find shortest after removing one unit type.

### Proposed solution / implementation approach
Filter each letter case-insensitively and rerun stack.

For each letter type, skip units of that type in either case, then perform the same reduction. Take the smallest surviving length. The alphabet is fixed, so this is a linear scan repeated at most 26 times.

### Expected outcome
Removing the best letter type from the published example leaves four units. On abAB, removing either of its two types allows the remainder to annihilate completely.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 4, 0, 0, 2, 0, 0.
  - Case 1: expected 4; actual 4
  - Case 2: expected 0; actual 0
  - Case 3: expected 0; actual 0
  - Case 4: expected 2; actual 2
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 4, 0, 0, 2, 0, 0.
  - Case 1: expected 4; actual 4
  - Case 2: expected 0; actual 0
  - Case 3: expected 0; actual 0
  - Case 4: expected 2; actual 2
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 4, 0, 0, 2, 0, 0.
  - Case 1: expected 4; actual 4
  - Case 2: expected 0; actual 0
  - Case 3: expected 0; actual 0
  - Case 4: expected 2; actual 2
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
