# 2021 · Day 08: Seven Segment Search

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/8

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The submarine’s displays use standard seven-segment digits, but each row has a different crossed wiring. Patterns shown before the divider provide the clues needed to read the four digits after it.

## Part 1 — Problem
Count outputs with unique segment counts.

### Proposed solution / implementation approach
Count lengths 2,3,4,7.

Count output tokens whose segment counts are two, three, four, or seven. Those lengths identify digits 1, 7, 4, and 8 even when the wires are permuted.

### Expected outcome
In the selected single-entry example all four outputs have five segments, so this count is 0.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 0, 2, 2, 0, 4, 2, 4.
  - Case 1: expected 0; actual 0
  - Case 2: expected 2; actual 2
  - Case 3: expected 2; actual 2
  - Case 4: expected 0; actual 0
  - Case 5: expected 4; actual 4
  - Case 6: expected 2; actual 2
  - Case 7: expected 4; actual 4
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 0, 2, 2, 0, 4, 2, 4.
  - Case 1: expected 0; actual 0
  - Case 2: expected 2; actual 2
  - Case 3: expected 2; actual 2
  - Case 4: expected 0; actual 0
  - Case 5: expected 4; actual 4
  - Case 6: expected 2; actual 2
  - Case 7: expected 4; actual 4
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 0, 2, 2, 0, 4, 2, 4.
  - Case 1: expected 0; actual 0
  - Case 2: expected 2; actual 2
  - Case 3: expected 2; actual 2
  - Case 4: expected 0; actual 0
  - Case 5: expected 4; actual 4
  - Case 6: expected 2; actual 2
  - Case 7: expected 4; actual 4

## Part 2 — Problem
Decode all outputs.

### Proposed solution / implementation approach
Deduce patterns by set inclusion among lengths five/six and known digits, then translate.

Identify the length-unique digits first. Find 9 among the six-segment patterns by containing 4, then distinguish 0 from 6 by whether it contains 1. Among the five-segment patterns, 3 contains 1, 5 is a subset of 6, and the remainder is 2. Check that the segment signatures correspond to one genuine wiring permutation before decoding the four outputs.

### Expected outcome
The same display decodes to 5353.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 5353, 128, 9647, 3520, 8888, 1010, 9856.
  - Case 1: expected 5353; actual 5353
  - Case 2: expected 128; actual 128
  - Case 3: expected 9647; actual 9647
  - Case 4: expected 3520; actual 3520
  - Case 5: expected 8888; actual 8888
  - Case 6: expected 1010; actual 1010
  - Case 7: expected 9856; actual 9856
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 5353, 128, 9647, 3520, 8888, 1010, 9856.
  - Case 1: expected 5353; actual 5353
  - Case 2: expected 128; actual 128
  - Case 3: expected 9647; actual 9647
  - Case 4: expected 3520; actual 3520
  - Case 5: expected 8888; actual 8888
  - Case 6: expected 1010; actual 1010
  - Case 7: expected 9856; actual 9856
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 5353, 128, 9647, 3520, 8888, 1010, 9856.
  - Case 1: expected 5353; actual 5353
  - Case 2: expected 128; actual 128
  - Case 3: expected 9647; actual 9647
  - Case 4: expected 3520; actual 3520
  - Case 5: expected 8888; actual 8888
  - Case 6: expected 1010; actual 1010
  - Case 7: expected 9856; actual 9856

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
