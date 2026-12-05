# 2017 · Day 08: I Heard You Like Registers

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/8

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A program passes along register instructions, but each write is contingent on a comparison. Trace the values from their initial zeroes.

## Part 1 — Problem
Find largest final register after conditional updates.

### Proposed solution / implementation approach
Parse instructions, default registers to zero, execute predicates and inc/dec.

Read both register names, the signed update and the predicate. Initialize named registers to zero, apply an update only if its comparison succeeds, and take the largest final value among those registers.

### Expected outcome
The public four-instruction example ends with maximum register value 1.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, -4, 4, 0.
  - Case 1: expected 1; actual 1
  - Case 2: expected -4; actual -4
  - Case 3: expected 4; actual 4
  - Case 4: expected 0; actual 0
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, -4, 4, 0.
  - Case 1: expected 1; actual 1
  - Case 2: expected -4; actual -4
  - Case 3: expected 4; actual 4
  - Case 4: expected 0; actual 0
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, -4, 4, 0.
  - Case 1: expected 1; actual 1
  - Case 2: expected -4; actual -4
  - Case 3: expected 4; actual 4
  - Case 4: expected 0; actual 0

## Part 2 — Problem
Find greatest register value ever held.

### Proposed solution / implementation approach
Track running maximum during execution.

Start the historical maximum at zero. After each applied update, compare the new value with that maximum; values of untouched registers cannot establish a new larger maximum.

### Expected outcome
The same execution reaches a historical maximum of 10.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 10, 0, 6, 0.
  - Case 1: expected 10; actual 10
  - Case 2: expected 0; actual 0
  - Case 3: expected 6; actual 6
  - Case 4: expected 0; actual 0
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 10, 0, 6, 0.
  - Case 1: expected 10; actual 10
  - Case 2: expected 0; actual 0
  - Case 3: expected 6; actual 6
  - Case 4: expected 0; actual 0
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 10, 0, 6, 0.
  - Case 1: expected 10; actual 10
  - Case 2: expected 0; actual 0
  - Case 3: expected 6; actual 6
  - Case 4: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
