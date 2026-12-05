# 2026 · Day 01: Dusty Shed

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2026/day/1

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Storms have grounded the elves’ aircraft. An old Christmas train will collect replacement supplies, but the inventory labels need decoding before departure.

## Part 1 — Problem
Find product of the three most frequent container IDs.

### Proposed solution / implementation approach
Build frequency map, sort IDs by descending frequency and multiply first three IDs.

Count repeated IDs regardless of their ordering in the list. Sort the frequency table, use the three largest counts to pick the IDs, and multiply those IDs rather than the counts.

### Expected outcome
Six independent IDs with distinct frequencies: output 1440. See the reproducible custom fixture for input.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — Corrected from uploaded static archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 120, 1440.
  - Case 1: expected 120; actual 120
  - Case 2: expected 1440; actual 1440
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 120, 1440.
  - Case 1: expected 120; actual 120
  - Case 2: expected 1440; actual 1440
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 120, 1440.
  - Case 1: expected 120; actual 120
  - Case 2: expected 1440; actual 1440

## Part 2 — Problem
Find product of the three least frequent IDs.

### Proposed solution / implementation approach
Sort same map ascending and multiply first three IDs; check ties against puzzle rules.

Reverse the frequency ordering and select the three least frequent IDs. The result is again the product of the IDs, not their frequencies.

### Expected outcome
Six independent IDs with distinct frequencies: output 3325. See the reproducible custom fixture for input.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — Corrected from uploaded static archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 6, 3325.
  - Case 1: expected 6; actual 6
  - Case 2: expected 3325; actual 3325
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 6, 3325.
  - Case 1: expected 6; actual 6
  - Case 2: expected 3325; actual 3325
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 6, 3325.
  - Case 1: expected 6; actual 6
  - Case 2: expected 3325; actual 3325

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
