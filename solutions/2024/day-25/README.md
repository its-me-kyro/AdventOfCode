# 2024 · Day 25: Code Chronicle

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/25

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The last checkpoint is secured with physical keys and pin locks. Compare their diagrams to count which keys can fit each lock without overlap.

## Part 1 — Problem
Count compatible lock/key profiles.

### Proposed solution / implementation approach
Convert schematics to column heights and count pairs whose sums fit interior height.

Separate lock diagrams with a filled top edge from key diagrams with a filled bottom edge. Count each pin or tooth into the shared interior, excluding the fixed edge row. A physical pair fits exactly when no column’s combined pin height exceeds the interior depth. Count duplicate objects as separate possible pairs.

### Expected outcome
The custom two-lock, two-key bitmap fixture has 2 compatible pairs, checked by overlaying every pair of drawings.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 14 reproducible sample/custom case(s) passed; expected output(s): 2, 2, 0, 0, 3, 1, 4, 0, 1, 5, 4, 2, 0, 4.
  - Case 1: expected 2; actual 2
  - Case 2: expected 2; actual 2
  - Case 3: expected 0; actual 0
  - Case 4: expected 0; actual 0
  - Case 5: expected 3; actual 3
  - Case 6: expected 1; actual 1
  - Case 7: expected 4; actual 4
  - Case 8: expected 0; actual 0
  - Case 9: expected 1; actual 1
  - Case 10: expected 5; actual 5
  - Case 11: expected 4; actual 4
  - Case 12: expected 2; actual 2
  - Case 13: expected 0; actual 0
  - Case 14: expected 4; actual 4
- JavaScript: sample-tested — 14 reproducible sample/custom case(s) passed; expected output(s): 2, 2, 0, 0, 3, 1, 4, 0, 1, 5, 4, 2, 0, 4.
  - Case 1: expected 2; actual 2
  - Case 2: expected 2; actual 2
  - Case 3: expected 0; actual 0
  - Case 4: expected 0; actual 0
  - Case 5: expected 3; actual 3
  - Case 6: expected 1; actual 1
  - Case 7: expected 4; actual 4
  - Case 8: expected 0; actual 0
  - Case 9: expected 1; actual 1
  - Case 10: expected 5; actual 5
  - Case 11: expected 4; actual 4
  - Case 12: expected 2; actual 2
  - Case 13: expected 0; actual 0
  - Case 14: expected 4; actual 4
- C++: sample-tested — 14 reproducible sample/custom case(s) passed; expected output(s): 2, 2, 0, 0, 3, 1, 4, 0, 1, 5, 4, 2, 0, 4.
  - Case 1: expected 2; actual 2
  - Case 2: expected 2; actual 2
  - Case 3: expected 0; actual 0
  - Case 4: expected 0; actual 0
  - Case 5: expected 3; actual 3
  - Case 6: expected 1; actual 1
  - Case 7: expected 4; actual 4
  - Case 8: expected 0; actual 0
  - Case 9: expected 1; actual 1
  - Case 10: expected 5; actual 5
  - Case 11: expected 4; actual 4
  - Case 12: expected 2; actual 2
  - Case 13: expected 0; actual 0
  - Case 14: expected 4; actual 4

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
