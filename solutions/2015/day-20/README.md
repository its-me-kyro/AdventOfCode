# 2015 · Day 20: Infinite Elves and Infinite Houses

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/20

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Elves deliver presents along routes based on their assigned numbers. Santa wants the first house to reach an input total.

## Part 1 — Problem
Find first house receiving enough presents.

### Proposed solution / implementation approach
Sieve divisors: elf e contributes 10e to every multiple; find first threshold hit.

Every elf contributes to houses whose numbers are multiples of the elf’s number. Accumulate gifts in a house-indexed array, then scan for the earliest house reaching the target.

### Expected outcome
Test case: 11 → 2. See the reproducible fixture for the exact input.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 2, 4, 6, 72.
  - Case 1: expected 2; actual 2
  - Case 2: expected 4; actual 4
  - Case 3: expected 6; actual 6
  - Case 4: expected 72; actual 72
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 2, 4, 6, 72.
  - Case 1: expected 2; actual 2
  - Case 2: expected 4; actual 4
  - Case 3: expected 6; actual 6
  - Case 4: expected 72; actual 72
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 2, 4, 6, 72.
  - Case 1: expected 2; actual 2
  - Case 2: expected 4; actual 4
  - Case 3: expected 6; actual 6
  - Case 4: expected 72; actual 72

## Part 2 — Problem
Elves contribute 11e to only first 50 houses.

### Proposed solution / implementation approach
Limit each sieve loop to 50 multiples and increase search bound if necessary.

Use the new gift multiplier and visit cap, so each elf contributes to at most its first 50 valid multiples. A safe search bound still exists because a house receives its own-number elf’s first delivery.

### Expected outcome
Test case: 11 → 1. See the reproducible fixture for the exact input.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, 4, 4, 72.
  - Case 1: expected 1; actual 1
  - Case 2: expected 4; actual 4
  - Case 3: expected 4; actual 4
  - Case 4: expected 72; actual 72
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, 4, 4, 72.
  - Case 1: expected 1; actual 1
  - Case 2: expected 4; actual 4
  - Case 3: expected 4; actual 4
  - Case 4: expected 72; actual 72
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, 4, 4, 72.
  - Case 1: expected 1; actual 1
  - Case 2: expected 4; actual 4
  - Case 3: expected 4; actual 4
  - Case 4: expected 72; actual 72

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
