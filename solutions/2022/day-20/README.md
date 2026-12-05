# 2022 · Day 20: Grove Positioning System

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/20

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
An encrypted list is supposed to guide movement through a grove. Mix the numbers in their original processing order before using zero as the reference point.

## Part 1 — Problem
Mix list then sum coordinates after zero.

### Proposed solution / implementation approach
Track original item identities and move each by value modulo n-1.

Keep an original index for every entry so equal numbers remain distinguishable. In original index order, remove each entry from its current position and reinsert it at that position plus its value modulo the shortened list length. Starting at the unique zero, sum the values recorded 1000, 2000, and 3000 positions onward in the resulting circle.

### Expected outcome
The published seven-entry example gives a coordinate sum of 3 after one mix.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 3, 3, 0, 16.
  - Case 1: expected 3; actual 3
  - Case 2: expected 3; actual 3
  - Case 3: expected 0; actual 0
  - Case 4: expected 16; actual 16
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 3, 3, 0, 16.
  - Case 1: expected 3; actual 3
  - Case 2: expected 3; actual 3
  - Case 3: expected 0; actual 0
  - Case 4: expected 16; actual 16
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 3, 3, 0, 16.
  - Case 1: expected 3; actual 3
  - Case 2: expected 3; actual 3
  - Case 3: expected 0; actual 0
  - Case 4: expected 16; actual 16

## Part 2 — Problem
Apply decryption key and ten mixing rounds.

### Proposed solution / implementation approach
Scale values, repeat mixing and read offsets 1000/2000/3000.

Scale every value by the decryption key before any movement. Mix ten times, always visiting entries in original index order, and compute the same three offsets in the final circle. Modulo is over the number of entries remaining after removal, not over the original length.

### Expected outcome
The same example gives 1623178306 after scaling and mixing ten times.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1623178306, 20289728825, 0, 8927480683.
  - Case 1: expected 1623178306; actual 1623178306
  - Case 2: expected 20289728825; actual 20289728825
  - Case 3: expected 0; actual 0
  - Case 4: expected 8927480683; actual 8927480683
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1623178306, 20289728825, 0, 8927480683.
  - Case 1: expected 1623178306; actual 1623178306
  - Case 2: expected 20289728825; actual 20289728825
  - Case 3: expected 0; actual 0
  - Case 4: expected 8927480683; actual 8927480683
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1623178306, 20289728825, 0, 8927480683.
  - Case 1: expected 1623178306; actual 1623178306
  - Case 2: expected 20289728825; actual 20289728825
  - Case 3: expected 0; actual 0
  - Case 4: expected 8927480683; actual 8927480683

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
