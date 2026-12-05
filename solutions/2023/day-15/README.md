# 2023 · Day 15: Lens Library

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/15

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A reindeer guides you through a lens storage room. Initialization steps first serve as hash inputs and later tell you how to arrange lenses in fixed boxes.

## Part 1 — Problem
Sum hash values of comma-separated steps.

### Proposed solution / implementation approach
For each character update h=(h+ASCII)*17 mod 256.

Ignore newline characters, then split at commas. Start every step’s hash at zero. For each ASCII character, add its value, multiply by seventeen, and retain the remainder modulo 256. Sum those independently computed step hashes.

### Expected outcome
The published initialization sequence hashes to 1320 in total.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 1320, 508, 716, 118, 1320.
  - Case 1: expected 1320; actual 1320
  - Case 2: expected 508; actual 508
  - Case 3: expected 716; actual 716
  - Case 4: expected 118; actual 118
  - Case 5: expected 1320; actual 1320
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 1320, 508, 716, 118, 1320.
  - Case 1: expected 1320; actual 1320
  - Case 2: expected 508; actual 508
  - Case 3: expected 716; actual 716
  - Case 4: expected 118; actual 118
  - Case 5: expected 1320; actual 1320
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 1320, 508, 716, 118, 1320.
  - Case 1: expected 1320; actual 1320
  - Case 2: expected 508; actual 508
  - Case 3: expected 716; actual 716
  - Case 4: expected 118; actual 118
  - Case 5: expected 1320; actual 1320

## Part 2 — Problem
Compute lens focusing power.

### Proposed solution / implementation approach
Maintain 256 ordered boxes; remove or update/append by label, sum indexed focal powers.

Hash only the lens label to choose a box. Remove a matching label if requested; otherwise update it without changing its position, or append it if it is new. Multiply each lens’s focal length by its one-based box and slot indices, then add the products.

### Expected outcome
The same sequence leaves lenses with combined focusing power 145.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 145, 19, 0, 492, 145.
  - Case 1: expected 145; actual 145
  - Case 2: expected 19; actual 19
  - Case 3: expected 0; actual 0
  - Case 4: expected 492; actual 492
  - Case 5: expected 145; actual 145
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 145, 19, 0, 492, 145.
  - Case 1: expected 145; actual 145
  - Case 2: expected 19; actual 19
  - Case 3: expected 0; actual 0
  - Case 4: expected 492; actual 492
  - Case 5: expected 145; actual 145
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 145, 19, 0, 492, 145.
  - Case 1: expected 145; actual 145
  - Case 2: expected 19; actual 19
  - Case 3: expected 0; actual 0
  - Case 4: expected 492; actual 492
  - Case 5: expected 145; actual 145

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
