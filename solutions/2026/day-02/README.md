# 2026 · Day 02: Fulminating Farmland

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2026/day/2

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The train reaches a farm that collects thunder. A farm robot follows colored waypoints, and the elves want to understand how far it travels.

## Part 1 — Problem
Compute robot travel along repeating roygbv waypoints.

### Proposed solution / implementation approach
Map each color to index and sum (next-current+6)%6 or 6, starting at red.

Keep a current position on the six-color cycle. For each target, walk forward to its next occurrence. An unchanged target still requires a full lap because the next occurrence is strictly ahead.

### Expected outcome
Independent route with repeated red waypoint: output 26. See the reproducible custom fixture for input.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — Corrected from uploaded static archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 16, 26.
  - Case 1: expected 16; actual 16
  - Case 2: expected 26; actual 26
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 16, 26.
  - Case 1: expected 16; actual 16
  - Case 2: expected 26; actual 26
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 16, 26.
  - Case 1: expected 16; actual 16
  - Case 2: expected 26; actual 26

## Part 2 — Problem
Reorder instructions to maximize travel distance.

### Proposed solution / implementation approach
Group identical colors, then visit occupied colors in decreasing cyclic order from red; each repeat contributes six, transitions choose furthest available next color.

Repeated visits to the same color consume full laps. Treat identical targets as a group and evaluate the traversal order of the unique colors; there are at most six, so this choice is small.

### Expected outcome
All distinct permutations of a six-instruction route: output 31. See the reproducible custom fixture for input.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — Corrected from uploaded static archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 25, 31.
  - Case 1: expected 25; actual 25
  - Case 2: expected 31; actual 31
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 25, 31.
  - Case 1: expected 25; actual 25
  - Case 2: expected 31; actual 31
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 25, 31.
  - Case 1: expected 25; actual 25
  - Case 2: expected 31; actual 31

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
