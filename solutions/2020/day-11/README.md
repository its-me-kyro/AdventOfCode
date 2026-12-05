# 2020 · Day 11: Seating System

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/11

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Passengers settle into a waiting area whose empty seats change occupancy according to how crowded each seat appears. The definition of a neighbor changes between the two models.

## Part 1 — Problem
Find occupied seats at equilibrium.

### Proposed solution / implementation approach
Simulate simultaneous changes using immediate neighbors and threshold four.

Precompute which of the eight adjacent positions are seats rather than floor. In each round, fill empty seats with no occupied neighbors and empty occupied seats with at least four occupied neighbors. Apply all changes simultaneously until there is no change.

### Expected outcome
Under adjacent-seat rules, the sample layout stabilizes at 37 occupied seats.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 37.
  - Case 1: expected 37; actual 37
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 37.
  - Case 1: expected 37; actual 37
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 37.
  - Case 1: expected 37; actual 37

## Part 2 — Problem
Use first visible seat in each direction, threshold five.

### Proposed solution / implementation approach
Precompute visible-neighbor lists and iterate until stable.

For each direction, scan past floor cells to find the first seat in view. Use the resulting visible-seat neighbors and empty occupied seats only when at least five of those seats are occupied. Continue with simultaneous rounds until the layout stabilizes.

### Expected outcome
Under visible-seat rules, the same sample stabilizes at 26 occupied seats.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 26.
  - Case 1: expected 26; actual 26
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 26.
  - Case 1: expected 26; actual 26
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 26.
  - Case 1: expected 26; actual 26

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
