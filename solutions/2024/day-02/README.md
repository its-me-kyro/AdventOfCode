# 2024 · Day 02: Red-Nosed Reports

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/2

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A set of safety reports lists changing readings. Decide which reports stay within limits, with and without removing one troublesome reading.

## Part 1 — Problem
Count reports with monotonic differences of magnitude 1–3.

### Proposed solution / implementation approach
Compute consecutive differences and check all in 1..3 or -3..-1.

Compute differences between adjacent readings. Each absolute change must be between one and three, and all changes must point in the same direction.

### Expected outcome
The first reproducible fixture gives 2. Exact fixture input is recorded in the test suite.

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
Allow removal of one level.

### Proposed solution / implementation approach
Test original and each single deletion for safety.

Accept reports that are already safe. Otherwise remove each entry in turn and check the basic rule on the resulting sequence. One successful removal is enough.

### Expected outcome
The first reproducible fixture gives 4. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 4.
  - Case 1: expected 4; actual 4
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 4.
  - Case 1: expected 4; actual 4
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 4.
  - Case 1: expected 4; actual 4

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
