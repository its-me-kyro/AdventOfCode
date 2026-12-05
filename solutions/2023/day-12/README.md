# 2023 · Day 12: Hot Springs

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/12

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A survey of hot springs has missing readings. The record gives the lengths and order of the damaged runs, but not their exact locations.

## Part 1 — Problem
Count assignments of unknown springs matching damaged group lengths.

### Proposed solution / implementation approach
Memoized DP over character index, group index and current run length.

Scan each row while counting arrangements by the next required group and the length of the open damaged run. A good spring can close a run only at its specified length, and a bad spring can extend it only within that limit. An unknown temporarily branches into both legal choices.

### Expected outcome
The six public rows have 21 arrangements in total.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 21, 1, 2, 1, 1, 0, 0, 1, 44352165.
  - Case 1: expected 21; actual 21
  - Case 2: expected 1; actual 1
  - Case 3: expected 2; actual 2
  - Case 4: expected 1; actual 1
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
  - Case 7: expected 0; actual 0
  - Case 8: expected 1; actual 1
  - Case 9: expected 44352165; actual 44352165
- JavaScript: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 21, 1, 2, 1, 1, 0, 0, 1, 44352165.
  - Case 1: expected 21; actual 21
  - Case 2: expected 1; actual 1
  - Case 3: expected 2; actual 2
  - Case 4: expected 1; actual 1
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
  - Case 7: expected 0; actual 0
  - Case 8: expected 1; actual 1
  - Case 9: expected 44352165; actual 44352165
- C++: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 21, 1, 2, 1, 1, 0, 0, 1, 44352165.
  - Case 1: expected 21; actual 21
  - Case 2: expected 1; actual 1
  - Case 3: expected 2; actual 2
  - Case 4: expected 1; actual 1
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
  - Case 7: expected 0; actual 0
  - Case 8: expected 1; actual 1
  - Case 9: expected 44352165; actual 44352165

## Part 2 — Problem
Repeat record and groups five times.

### Proposed solution / implementation approach
Expand pattern with question mark separators and reuse DP.

Join five copies of a row with unknown springs between them and repeat the group list five times. Run the same state transitions on the expanded row. Equivalent states share a count, so the solver does not enumerate every assignment, and exact integer arithmetic preserves large totals.

### Expected outcome
The same rows unfold to 525,152 arrangements. An independently counted singleton-placement fixture also checks a total beyond 64 bits.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 525152, 1, 252, 1, 1, 0, 0, 1, 145612232411930963623597884202487422611540.
  - Case 1: expected 525152; actual 525152
  - Case 2: expected 1; actual 1
  - Case 3: expected 252; actual 252
  - Case 4: expected 1; actual 1
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
  - Case 7: expected 0; actual 0
  - Case 8: expected 1; actual 1
  - Case 9: expected 145612232411930963623597884202487422611540; actual 145612232411930963623597884202487422611540
- JavaScript: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 525152, 1, 252, 1, 1, 0, 0, 1, 145612232411930963623597884202487422611540.
  - Case 1: expected 525152; actual 525152
  - Case 2: expected 1; actual 1
  - Case 3: expected 252; actual 252
  - Case 4: expected 1; actual 1
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
  - Case 7: expected 0; actual 0
  - Case 8: expected 1; actual 1
  - Case 9: expected 145612232411930963623597884202487422611540; actual 145612232411930963623597884202487422611540
- C++: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 525152, 1, 252, 1, 1, 0, 0, 1, 145612232411930963623597884202487422611540.
  - Case 1: expected 525152; actual 525152
  - Case 2: expected 1; actual 1
  - Case 3: expected 252; actual 252
  - Case 4: expected 1; actual 1
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
  - Case 7: expected 0; actual 0
  - Case 8: expected 1; actual 1
  - Case 9: expected 145612232411930963623597884202487422611540; actual 145612232411930963623597884202487422611540

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
