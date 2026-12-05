# 2025 · Day 05: Cafeteria

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2025/day/5

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The kitchen elves have lost track of which ingredients are fresh after changing inventory systems. Use the recorded ID ranges to identify safe supplies.

## Part 1 — Problem
Count available ingredient IDs falling in fresh ranges.

### Proposed solution / implementation approach
Merge inclusive intervals and check each queried ID.

Sort and merge the inclusive ID intervals, coalescing overlaps and adjacent ranges. Test each available ID against the merged list.

### Expected outcome
Three custom ranges (1–4, 3–6, 9–10) with five candidate IDs: 3. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 2.
  - Case 1: expected 3; actual 3
  - Case 2: expected 2; actual 2
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 2.
  - Case 1: expected 3; actual 3
  - Case 2: expected 2; actual 2
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 2.
  - Case 1: expected 3; actual 3
  - Case 2: expected 2; actual 2

## Part 2 — Problem
Count all distinct fresh IDs represented by ranges.

### Proposed solution / implementation approach
Sum lengths of merged inclusive intervals.

Add the lengths of the merged intervals, counting both endpoints. Because the intervals are disjoint after merging, an ID is never counted twice.

### Expected outcome
Three custom ranges (1–4, 3–6, 9–10) with five candidate IDs: 8. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 8, 6.
  - Case 1: expected 8; actual 8
  - Case 2: expected 6; actual 6
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 8, 6.
  - Case 1: expected 8; actual 8
  - Case 2: expected 6; actual 6
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 8, 6.
  - Case 1: expected 8; actual 8
  - Case 2: expected 6; actual 6

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
