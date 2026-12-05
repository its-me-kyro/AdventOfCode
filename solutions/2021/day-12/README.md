# 2021 · Day 12: Passage Pathing

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/12

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The crew charts passages between small and large caves and wants to count all legal ways to reach the exit.

## Part 1 — Problem
Count start-to-end paths visiting small caves at most once.

### Proposed solution / implementation approach
DFS with small-cave visited mask; memoize states if graph has finite paths.

A state records the current cave, which small caves were visited, and whether a repeat is already disallowed. Remove states that cannot reach the exit. On the remaining acyclic graph, compute counts backward from the exit; a productive cycle instead means infinitely many legal paths.

### Expected outcome
The published seven-edge cave example has 10 legal routes with no small-cave repeat.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 226, 10, infinite, 1, 1, 0, 1, 7.
  - Case 1: expected 226; actual 226
  - Case 2: expected 10; actual 10
  - Case 3: expected infinite; actual infinite
  - Case 4: expected 1; actual 1
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
  - Case 7: expected 1; actual 1
  - Case 8: expected 7; actual 7
- JavaScript: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 226, 10, infinite, 1, 1, 0, 1, 7.
  - Case 1: expected 226; actual 226
  - Case 2: expected 10; actual 10
  - Case 3: expected infinite; actual infinite
  - Case 4: expected 1; actual 1
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
  - Case 7: expected 1; actual 1
  - Case 8: expected 7; actual 7
- C++: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 226, 10, infinite, 1, 1, 0, 1, 7.
  - Case 1: expected 226; actual 226
  - Case 2: expected 10; actual 10
  - Case 3: expected infinite; actual infinite
  - Case 4: expected 1; actual 1
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
  - Case 7: expected 1; actual 1
  - Case 8: expected 7; actual 7

## Part 2 — Problem
Allow one small cave twice.

### Proposed solution / implementation approach
Add flag for used double visit and prohibit revisiting start/end.

Use the same state graph, but allow the first repeated visit to an ordinary small cave to consume a single repeat allowance. Never revisit start or leave end. Productive-cycle detection remains necessary because large caves are unrestricted.

### Expected outcome
Allowing one ordinary small cave to be visited twice raises that same total to 36.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 3509, 36, infinite, infinite, 1, 0, 1, 17.
  - Case 1: expected 3509; actual 3509
  - Case 2: expected 36; actual 36
  - Case 3: expected infinite; actual infinite
  - Case 4: expected infinite; actual infinite
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
  - Case 7: expected 1; actual 1
  - Case 8: expected 17; actual 17
- JavaScript: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 3509, 36, infinite, infinite, 1, 0, 1, 17.
  - Case 1: expected 3509; actual 3509
  - Case 2: expected 36; actual 36
  - Case 3: expected infinite; actual infinite
  - Case 4: expected infinite; actual infinite
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
  - Case 7: expected 1; actual 1
  - Case 8: expected 17; actual 17
- C++: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 3509, 36, infinite, infinite, 1, 0, 1, 17.
  - Case 1: expected 3509; actual 3509
  - Case 2: expected 36; actual 36
  - Case 3: expected infinite; actual infinite
  - Case 4: expected infinite; actual infinite
  - Case 5: expected 1; actual 1
  - Case 6: expected 0; actual 0
  - Case 7: expected 1; actual 1
  - Case 8: expected 17; actual 17

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
