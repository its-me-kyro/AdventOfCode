# 2025 · Day 02: Gift Shop

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2025/day/2

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
At the gift shop, a young elf has accidentally created patterned product IDs. You need to clean up the inventory records before continuing into the base.

## Part 1 — Problem
Sum invalid IDs made of a repeated half in given ranges.

### Proposed solution / implementation approach
Enumerate relevant decimal halves by length, concatenate each with itself and test range membership.

Generate valid-length repeated halves directly instead of scanning each integer in a large interval. At each even digit length, concatenate a half with itself and check inclusion.

### Expected outcome
Three custom inclusive ranges: 11–22, 95–115, and 998–1012: 1142. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1142.
  - Case 1: expected 1142; actual 1142
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1142.
  - Case 1: expected 1142; actual 1142
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1142.
  - Case 1: expected 1142; actual 1142

## Part 2 — Problem
Include any repeated shorter digit sequence at least twice.

### Proposed solution / implementation approach
Generate repetitions of all feasible base lengths, exclude leading zero and deduplicate invalid IDs before summing.

For each possible repeat count of at least two, construct repeated digit blocks with no leading zero. Deduplicate IDs that can be represented with more than one block length before summing.

### Expected outcome
Three custom inclusive ranges: 11–22, 95–115, and 998–1012: 2252. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2252.
  - Case 1: expected 2252; actual 2252
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2252.
  - Case 1: expected 2252; actual 2252
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2252.
  - Case 1: expected 2252; actual 2252

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
