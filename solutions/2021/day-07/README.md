# 2021 · Day 07: The Treachery of Whales

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/7

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A fleet of crabs wants to regroup at one horizontal position. The crew must choose a meeting point under two different fuel schedules.

## Part 1 — Problem
Minimize linear alignment fuel.

### Proposed solution / implementation approach
Use median of positions and sum absolute distances.

For linear fuel, choosing a median minimizes the sum of absolute distances. Moving one step toward the median lowers the cost on at least as many crabs as it raises. Calculate the median once, then sum distances to it.

### Expected outcome
The ten-position example has minimum linear fuel 37.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 37, 32, 1, 1, 200000000, 0, 19, 47, 12, 63.
  - Case 1: expected 37; actual 37
  - Case 2: expected 32; actual 32
  - Case 3: expected 1; actual 1
  - Case 4: expected 1; actual 1
  - Case 5: expected 200000000; actual 200000000
  - Case 6: expected 0; actual 0
  - Case 7: expected 19; actual 19
  - Case 8: expected 47; actual 47
  - Case 9: expected 12; actual 12
  - Case 10: expected 63; actual 63
- JavaScript: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 37, 32, 1, 1, 200000000, 0, 19, 47, 12, 63.
  - Case 1: expected 37; actual 37
  - Case 2: expected 32; actual 32
  - Case 3: expected 1; actual 1
  - Case 4: expected 1; actual 1
  - Case 5: expected 200000000; actual 200000000
  - Case 6: expected 0; actual 0
  - Case 7: expected 19; actual 19
  - Case 8: expected 47; actual 47
  - Case 9: expected 12; actual 12
  - Case 10: expected 63; actual 63
- C++: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 37, 32, 1, 1, 200000000, 0, 19, 47, 12, 63.
  - Case 1: expected 37; actual 37
  - Case 2: expected 32; actual 32
  - Case 3: expected 1; actual 1
  - Case 4: expected 1; actual 1
  - Case 5: expected 200000000; actual 200000000
  - Case 6: expected 0; actual 0
  - Case 7: expected 19; actual 19
  - Case 8: expected 47; actual 47
  - Case 9: expected 12; actual 12
  - Case 10: expected 63; actual 63

## Part 2 — Problem
Use triangular distance cost.

### Proposed solution / implementation approach
Test integer candidates around mean, sum d(d+1)/2.

A distance d costs the triangular number d(d+1)/2. The total cost is discretely convex, and its forward difference is n times the candidate position minus the sum of the crab positions, plus the number of crabs at or to its left. The sign change occurs at the floor or ceiling of the mean, so test those adjacent integers exactly.

### Expected outcome
Under triangular fuel, the same example has minimum fuel 168.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 168, 151, 1, 1, 10000000100000000, 0, 95, 338, 55, 437.
  - Case 1: expected 168; actual 168
  - Case 2: expected 151; actual 151
  - Case 3: expected 1; actual 1
  - Case 4: expected 1; actual 1
  - Case 5: expected 10000000100000000; actual 10000000100000000
  - Case 6: expected 0; actual 0
  - Case 7: expected 95; actual 95
  - Case 8: expected 338; actual 338
  - Case 9: expected 55; actual 55
  - Case 10: expected 437; actual 437
- JavaScript: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 168, 151, 1, 1, 10000000100000000, 0, 95, 338, 55, 437.
  - Case 1: expected 168; actual 168
  - Case 2: expected 151; actual 151
  - Case 3: expected 1; actual 1
  - Case 4: expected 1; actual 1
  - Case 5: expected 10000000100000000; actual 10000000100000000
  - Case 6: expected 0; actual 0
  - Case 7: expected 95; actual 95
  - Case 8: expected 338; actual 338
  - Case 9: expected 55; actual 55
  - Case 10: expected 437; actual 437
- C++: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 168, 151, 1, 1, 10000000100000000, 0, 95, 338, 55, 437.
  - Case 1: expected 168; actual 168
  - Case 2: expected 151; actual 151
  - Case 3: expected 1; actual 1
  - Case 4: expected 1; actual 1
  - Case 5: expected 10000000100000000; actual 10000000100000000
  - Case 6: expected 0; actual 0
  - Case 7: expected 95; actual 95
  - Case 8: expected 338; actual 338
  - Case 9: expected 55; actual 55
  - Case 10: expected 437; actual 437

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
