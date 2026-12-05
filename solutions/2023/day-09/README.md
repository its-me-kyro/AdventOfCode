# 2023 · Day 09: Mirage Maintenance

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/9

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
An environmental report gives short number histories. Extend each history in one direction and then in the other using its finite differences.

## Part 1 — Problem
Sum extrapolated next sequence values.

### Proposed solution / implementation approach
Build finite difference rows until zero, sum last values upward.

Repeatedly subtract neighboring values to get the next difference row. Starting from the bottom, add the last value from each row to extend the history forward.

### Expected outcome
Extending the three published histories forward gives a summed answer of 114.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 114, 2, 4, -10, -1, 16, -455.
  - Case 1: expected 114; actual 114
  - Case 2: expected 2; actual 2
  - Case 3: expected 4; actual 4
  - Case 4: expected -10; actual -10
  - Case 5: expected -1; actual -1
  - Case 6: expected 16; actual 16
  - Case 7: expected -455; actual -455
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 114, 2, 4, -10, -1, 16, -455.
  - Case 1: expected 114; actual 114
  - Case 2: expected 2; actual 2
  - Case 3: expected 4; actual 4
  - Case 4: expected -10; actual -10
  - Case 5: expected -1; actual -1
  - Case 6: expected 16; actual 16
  - Case 7: expected -455; actual -455
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 114, 2, 4, -10, -1, 16, -455.
  - Case 1: expected 114; actual 114
  - Case 2: expected 2; actual 2
  - Case 3: expected 4; actual 4
  - Case 4: expected -10; actual -10
  - Case 5: expected -1; actual -1
  - Case 6: expected 16; actual 16
  - Case 7: expected -455; actual -455

## Part 2 — Problem
Extrapolate previous values.

### Proposed solution / implementation approach
Fold first values upward by subtraction.

Use the first value of every row instead. Work upward subtracting the extrapolated lower-row difference from each current first value. A singleton row is sufficient to treat the remaining difference as constant.

### Expected outcome
Extending them backward gives a summed answer of 2.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 2, 2, 4, 2, -1, -8, 0.
  - Case 1: expected 2; actual 2
  - Case 2: expected 2; actual 2
  - Case 3: expected 4; actual 4
  - Case 4: expected 2; actual 2
  - Case 5: expected -1; actual -1
  - Case 6: expected -8; actual -8
  - Case 7: expected 0; actual 0
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 2, 2, 4, 2, -1, -8, 0.
  - Case 1: expected 2; actual 2
  - Case 2: expected 2; actual 2
  - Case 3: expected 4; actual 4
  - Case 4: expected 2; actual 2
  - Case 5: expected -1; actual -1
  - Case 6: expected -8; actual -8
  - Case 7: expected 0; actual 0
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 2, 2, 4, 2, -1, -8, 0.
  - Case 1: expected 2; actual 2
  - Case 2: expected 2; actual 2
  - Case 3: expected 4; actual 4
  - Case 4: expected 2; actual 2
  - Case 5: expected -1; actual -1
  - Case 6: expected -8; actual -8
  - Case 7: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
