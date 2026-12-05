# 2023 · Day 06: Wait For It

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/6

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A boat travels farther if it spends some of each race gaining speed before moving. Determine which integer hold times strictly beat the recorded distance.

## Part 1 — Problem
Multiply number of winning charge times per race.

### Proposed solution / implementation approach
Solve integer inequality h*(T-h)>D with binary search boundaries.

A hold h in a race lasting t travels h × (t − h). The distance increases up to the midpoint and mirrors afterward. Binary-search the first strictly winning hold on the left and count through its mirrored endpoint; multiply the per-race counts.

### Expected outcome
The three-race example gives a product of 288 winning choices.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 288, 0, 3, 2999999999999999993, 0, 0, 63, 0, 0.
  - Case 1: expected 288; actual 288
  - Case 2: expected 0; actual 0
  - Case 3: expected 3; actual 3
  - Case 4: expected 2999999999999999993; actual 2999999999999999993
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 63; actual 63
  - Case 8: expected 0; actual 0
  - Case 9: expected 0; actual 0
- JavaScript: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 288, 0, 3, 2999999999999999993, 0, 0, 63, 0, 0.
  - Case 1: expected 288; actual 288
  - Case 2: expected 0; actual 0
  - Case 3: expected 3; actual 3
  - Case 4: expected 2999999999999999993; actual 2999999999999999993
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 63; actual 63
  - Case 8: expected 0; actual 0
  - Case 9: expected 0; actual 0
- C++: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 288, 0, 3, 2999999999999999993, 0, 0, 63, 0, 0.
  - Case 1: expected 288; actual 288
  - Case 2: expected 0; actual 0
  - Case 3: expected 3; actual 3
  - Case 4: expected 2999999999999999993; actual 2999999999999999993
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 63; actual 63
  - Case 8: expected 0; actual 0
  - Case 9: expected 0; actual 0

## Part 2 — Problem
Combine digits into single long race.

### Proposed solution / implementation approach
Use same integer-safe binary searches without enumeration.

Concatenate the time digits into one value and the distance digits into one value, then use the same integer search. Avoid floating-point roots, since ties at integral boundaries do not win.

### Expected outcome
The joined race in the same example has 71503 strictly winning choices.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 71503, 0, 3, 2999999999999999993, 0, 32, 1009, 0, 0.
  - Case 1: expected 71503; actual 71503
  - Case 2: expected 0; actual 0
  - Case 3: expected 3; actual 3
  - Case 4: expected 2999999999999999993; actual 2999999999999999993
  - Case 5: expected 0; actual 0
  - Case 6: expected 32; actual 32
  - Case 7: expected 1009; actual 1009
  - Case 8: expected 0; actual 0
  - Case 9: expected 0; actual 0
- JavaScript: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 71503, 0, 3, 2999999999999999993, 0, 32, 1009, 0, 0.
  - Case 1: expected 71503; actual 71503
  - Case 2: expected 0; actual 0
  - Case 3: expected 3; actual 3
  - Case 4: expected 2999999999999999993; actual 2999999999999999993
  - Case 5: expected 0; actual 0
  - Case 6: expected 32; actual 32
  - Case 7: expected 1009; actual 1009
  - Case 8: expected 0; actual 0
  - Case 9: expected 0; actual 0
- C++: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 71503, 0, 3, 2999999999999999993, 0, 32, 1009, 0, 0.
  - Case 1: expected 71503; actual 71503
  - Case 2: expected 0; actual 0
  - Case 3: expected 3; actual 3
  - Case 4: expected 2999999999999999993; actual 2999999999999999993
  - Case 5: expected 0; actual 0
  - Case 6: expected 32; actual 32
  - Case 7: expected 1009; actual 1009
  - Case 8: expected 0; actual 0
  - Case 9: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
