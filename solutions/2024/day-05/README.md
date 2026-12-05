# 2024 · Day 05: Print Queue

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/5

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The printing staff have rules about which pages must come before others. The party needs to distinguish correct manual updates from those needing repair.

## Part 1 — Problem
Sum middle pages of correctly ordered updates.

### Proposed solution / implementation approach
Check applicable precedence pairs using position map.

For each update index its pages by their positions. Keep only the rules whose two pages are present in this update, and test that each left-hand page occurs earlier. Sum the middle pages of valid updates.

### Expected outcome
In the custom rule set 1→2→3 with an unrelated 7↔8 cycle, updates 1,2,3 and 3,4,1 are valid and contribute their middle pages 2 and 4, for 6.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 6, 2, 0, 0, 0, 0, 0, 0.
  - Case 1: expected 6; actual 6
  - Case 2: expected 2; actual 2
  - Case 3: expected 0; actual 0
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 0; actual 0
  - Case 8: expected 0; actual 0
- JavaScript: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 6, 2, 0, 0, 0, 0, 0, 0.
  - Case 1: expected 6; actual 6
  - Case 2: expected 2; actual 2
  - Case 3: expected 0; actual 0
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 0; actual 0
  - Case 8: expected 0; actual 0
- C++: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 6, 2, 0, 0, 0, 0, 0, 0.
  - Case 1: expected 6; actual 6
  - Case 2: expected 2; actual 2
  - Case 3: expected 0; actual 0
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 0; actual 0
  - Case 8: expected 0; actual 0

## Part 2 — Problem
Fix invalid updates and sum their middle pages.

### Proposed solution / implementation approach
Topologically sort induced precedence DAG for each invalid update.

For each invalid update, topologically sort its induced rule graph. Repeated rules are deduplicated. If several pages are ready at the same time, keep their original relative preference; valid puzzle updates determine the intended order. A cycle within an update produces an error rather than an invented order.

### Expected outcome
In that same fixture, the only invalid update 3,2,1 repairs to 1,2,3 and contributes the middle page 2.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 2, 3, 14, 15, 11, 19, 12, 13.
  - Case 1: expected 2; actual 2
  - Case 2: expected 3; actual 3
  - Case 3: expected 14; actual 14
  - Case 4: expected 15; actual 15
  - Case 5: expected 11; actual 11
  - Case 6: expected 19; actual 19
  - Case 7: expected 12; actual 12
  - Case 8: expected 13; actual 13
- JavaScript: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 2, 3, 14, 15, 11, 19, 12, 13.
  - Case 1: expected 2; actual 2
  - Case 2: expected 3; actual 3
  - Case 3: expected 14; actual 14
  - Case 4: expected 15; actual 15
  - Case 5: expected 11; actual 11
  - Case 6: expected 19; actual 19
  - Case 7: expected 12; actual 12
  - Case 8: expected 13; actual 13
- C++: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 2, 3, 14, 15, 11, 19, 12, 13.
  - Case 1: expected 2; actual 2
  - Case 2: expected 3; actual 3
  - Case 3: expected 14; actual 14
  - Case 4: expected 15; actual 15
  - Case 5: expected 11; actual 11
  - Case 6: expected 19; actual 19
  - Case 7: expected 12; actual 12
  - Case 8: expected 13; actual 13

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
