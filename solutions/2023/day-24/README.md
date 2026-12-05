# 2023 · Day 24: Never Tell Me The Odds

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/24

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Hailstones are moving past the island on straight trajectories. First ask whether pairs will cross in a selected square, then work out one rock trajectory that could intersect every stone at the right time.

## Part 1 — Problem
Count future XY hail intersections within test bounds.

### Proposed solution / implementation approach
Solve 2D linear pair intersection using exact rationals and nonnegative times.

Solve each pair's two horizontal equations using their direction determinant. Normalize its sign and reject negative times. Keep intersection coordinates as integer numerators over that determinant so vertical tracks and points exactly on a boundary are checked without rounding.

### Expected outcome
The public example has 2 intersections when run with --min 7 --max 27. The independent vertical/past-path fixture returns 4 for --min -5 --max 7.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 4, 5, 5, 5, 3, 5, 8, 12.
  - Case 1: expected 4; actual 4; arguments: --min -5 --max 7
  - Case 2: expected 5; actual 5
  - Case 3: expected 5; actual 5; arguments: --min 99999999999999999999999999999999990 --max 100000000000000000000000000000000010
  - Case 4: expected 5; actual 5; arguments: --min -17 --max 17
  - Case 5: expected 3; actual 3; arguments: --min -17 --max 17
  - Case 6: expected 5; actual 5; arguments: --min -17 --max 17
  - Case 7: expected 8; actual 8; arguments: --min -17 --max 17
  - Case 8: expected 12; actual 12; arguments: --min -17 --max 17
- JavaScript: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 4, 5, 5, 5, 3, 5, 8, 12.
  - Case 1: expected 4; actual 4; arguments: --min -5 --max 7
  - Case 2: expected 5; actual 5
  - Case 3: expected 5; actual 5; arguments: --min 99999999999999999999999999999999990 --max 100000000000000000000000000000000010
  - Case 4: expected 5; actual 5; arguments: --min -17 --max 17
  - Case 5: expected 3; actual 3; arguments: --min -17 --max 17
  - Case 6: expected 5; actual 5; arguments: --min -17 --max 17
  - Case 7: expected 8; actual 8; arguments: --min -17 --max 17
  - Case 8: expected 12; actual 12; arguments: --min -17 --max 17
- C++: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 4, 5, 5, 5, 3, 5, 8, 12.
  - Case 1: expected 4; actual 4; arguments: --min -5 --max 7
  - Case 2: expected 5; actual 5
  - Case 3: expected 5; actual 5; arguments: --min 99999999999999999999999999999999990 --max 100000000000000000000000000000000010
  - Case 4: expected 5; actual 5; arguments: --min -17 --max 17
  - Case 5: expected 3; actual 3; arguments: --min -17 --max 17
  - Case 6: expected 5; actual 5; arguments: --min -17 --max 17
  - Case 7: expected 8; actual 8; arguments: --min -17 --max 17
  - Case 8: expected 12; actual 12; arguments: --min -17 --max 17

## Part 2 — Problem
Find rock trajectory intersecting all hailstones.

### Proposed solution / implementation approach
Subtract cross-product equations for pairs to linearize six unknowns; solve exactly and verify all times.

For a candidate rock, the separation vector and relative velocity of each stone must have zero cross product. Subtract one stone's equation from the others to cancel the common rock-position cross rock-velocity term. Solve six independent integer rows with fraction-free elimination and verify a single nonnegative collision time against all three coordinates of every hailstone.

### Expected outcome
The public example gives position sum 47. The independent fixture created from rock position (17, -2, 12) recovers sum 27.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 27, 900000000000000, -100, 99000000000000000000000000000000000, 0.
  - Case 1: expected 27; actual 27
  - Case 2: expected 900000000000000; actual 900000000000000
  - Case 3: expected -100; actual -100
  - Case 4: expected 99000000000000000000000000000000000; actual 99000000000000000000000000000000000
  - Case 5: expected 0; actual 0
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 27, 900000000000000, -100, 99000000000000000000000000000000000, 0.
  - Case 1: expected 27; actual 27
  - Case 2: expected 900000000000000; actual 900000000000000
  - Case 3: expected -100; actual -100
  - Case 4: expected 99000000000000000000000000000000000; actual 99000000000000000000000000000000000
  - Case 5: expected 0; actual 0
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 27, 900000000000000, -100, 99000000000000000000000000000000000, 0.
  - Case 1: expected 27; actual 27
  - Case 2: expected 900000000000000; actual 900000000000000
  - Case 3: expected -100; actual -100
  - Case 4: expected 99000000000000000000000000000000000; actual 99000000000000000000000000000000000
  - Case 5: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
