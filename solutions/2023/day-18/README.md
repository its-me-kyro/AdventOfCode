# 2023 · Day 18: Lavaduct Lagoon

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/18

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
You help excavate a pool by following a closed trench plan. Color annotations on the plan encode a second, much larger set of movements.

## Part 1 — Problem
Find area dug including boundary.

### Proposed solution / implementation approach
Trace polygon, calculate shoelace area and boundary length; Pick gives area+B/2+1.

Track each vertex and accumulate the signed shoelace sum together with the number of unit boundary steps. Pick’s theorem converts doubled polygon area plus boundary length into the count of interior and boundary squares. This assumes the puzzle’s simple closed lattice trench.

### Expected outcome
The published visible instructions enclose 62 cubic meters including the trench.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 62, 12, 24, 4, 100000000000000000800002000000000000000016.
  - Case 1: expected 62; actual 62
  - Case 2: expected 12; actual 12
  - Case 3: expected 24; actual 24
  - Case 4: expected 4; actual 4
  - Case 5: expected 100000000000000000800002000000000000000016; actual 100000000000000000800002000000000000000016
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 62, 12, 24, 4, 100000000000000000800002000000000000000016.
  - Case 1: expected 62; actual 62
  - Case 2: expected 12; actual 12
  - Case 3: expected 24; actual 24
  - Case 4: expected 4; actual 4
  - Case 5: expected 100000000000000000800002000000000000000016; actual 100000000000000000800002000000000000000016
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 62, 12, 24, 4, 100000000000000000800002000000000000000016.
  - Case 1: expected 62; actual 62
  - Case 2: expected 12; actual 12
  - Case 3: expected 24; actual 24
  - Case 4: expected 4; actual 4
  - Case 5: expected 100000000000000000800002000000000000000016; actual 100000000000000000800002000000000000000016

## Part 2 — Problem
Decode lengths/directions from hex color.

### Proposed solution / implementation approach
Parse encoded instructions and apply same polygon calculation with large ints.

Read all but the last hexadecimal character as length, and decode the last character as right, down, left, or up. Apply the same lattice area method with exact integers; walking individual units is unnecessary.

### Expected outcome
Decoding the colors in that same example gives 952408144115.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 952408144115, 25, 35, 25, 100000000000000000800002000000000000000016.
  - Case 1: expected 952408144115; actual 952408144115
  - Case 2: expected 25; actual 25
  - Case 3: expected 35; actual 35
  - Case 4: expected 25; actual 25
  - Case 5: expected 100000000000000000800002000000000000000016; actual 100000000000000000800002000000000000000016
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 952408144115, 25, 35, 25, 100000000000000000800002000000000000000016.
  - Case 1: expected 952408144115; actual 952408144115
  - Case 2: expected 25; actual 25
  - Case 3: expected 35; actual 35
  - Case 4: expected 25; actual 25
  - Case 5: expected 100000000000000000800002000000000000000016; actual 100000000000000000800002000000000000000016
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 952408144115, 25, 35, 25, 100000000000000000800002000000000000000016.
  - Case 1: expected 952408144115; actual 952408144115
  - Case 2: expected 25; actual 25
  - Case 3: expected 35; actual 35
  - Case 4: expected 25; actual 25
  - Case 5: expected 100000000000000000800002000000000000000016; actual 100000000000000000800002000000000000000016

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
