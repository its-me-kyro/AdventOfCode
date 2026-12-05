# 2015 · Day 03: Perfectly Spherical Houses in a Vacuum

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/3

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Santa delivers presents to houses on a grid, first alone and then with a robotic helper.

## Original note from uploaded project
Follow grid moves and count distinct houses, then split the moves between two walkers.

## Part 1 — Problem
Count houses visited by Santa.

### Proposed solution / implementation approach
Walk grid from origin and insert positions in a set.

Map each arrow to one change in integer coordinates and record the origin plus each resulting position in a set. Counting distinct positions counts distinct houses.

### Expected outcome
Example: ^>v< visits 4 houses.

### Source code
- [Python](part-1/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2

## Part 2 — Problem
Count houses visited by Santa and Robo-Santa alternating moves.

### Proposed solution / implementation approach
Maintain two positions and one shared visited set.

Keep two separate coordinates and dispatch alternate arrows to each mover. Both use the same visited set, so revisiting a house from either route does not count it twice.

### Expected outcome
Example: ^v visits 3 houses with alternating walkers.

### Source code
- [Python](part-2/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 11.
  - Case 1: expected 11; actual 11
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 11.
  - Case 1: expected 11; actual 11
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 11.
  - Case 1: expected 11; actual 11

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
