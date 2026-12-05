# 2024 · Day 06: Guard Gallivant

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/6

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A guard patrols the facility by moving straight until an obstacle makes them turn. The second question asks where one new obstruction would make that patrol repeat.

## Part 1 — Problem
Count distinct cells before guard exits.

### Proposed solution / implementation approach
Simulate forward moves and clockwise obstacle turns.

Precompute the next state for every square and heading. It either exits, steps forward, or turns right in place. Simulate while remembering both position and heading, and separately count each square visited at least once.

### Expected outcome
A guard alone on the one-cell map ^ exits after visiting 1 position.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 15 reproducible sample/custom case(s) passed; expected output(s): 1, 1, 3, 4, 4, 3, 8, 5, 5, 5, 3, 4, 4, 3, 3.
  - Case 1: expected 1; actual 1
  - Case 2: expected 1; actual 1
  - Case 3: expected 3; actual 3
  - Case 4: expected 4; actual 4
  - Case 5: expected 4; actual 4
  - Case 6: expected 3; actual 3
  - Case 7: expected 8; actual 8
  - Case 8: expected 5; actual 5
  - Case 9: expected 5; actual 5
  - Case 10: expected 5; actual 5
  - Case 11: expected 3; actual 3
  - Case 12: expected 4; actual 4
  - Case 13: expected 4; actual 4
  - Case 14: expected 3; actual 3
  - Case 15: expected 3; actual 3
- JavaScript: sample-tested — 15 reproducible sample/custom case(s) passed; expected output(s): 1, 1, 3, 4, 4, 3, 8, 5, 5, 5, 3, 4, 4, 3, 3.
  - Case 1: expected 1; actual 1
  - Case 2: expected 1; actual 1
  - Case 3: expected 3; actual 3
  - Case 4: expected 4; actual 4
  - Case 5: expected 4; actual 4
  - Case 6: expected 3; actual 3
  - Case 7: expected 8; actual 8
  - Case 8: expected 5; actual 5
  - Case 9: expected 5; actual 5
  - Case 10: expected 5; actual 5
  - Case 11: expected 3; actual 3
  - Case 12: expected 4; actual 4
  - Case 13: expected 4; actual 4
  - Case 14: expected 3; actual 3
  - Case 15: expected 3; actual 3
- C++: sample-tested — 15 reproducible sample/custom case(s) passed; expected output(s): 1, 1, 3, 4, 4, 3, 8, 5, 5, 5, 3, 4, 4, 3, 3.
  - Case 1: expected 1; actual 1
  - Case 2: expected 1; actual 1
  - Case 3: expected 3; actual 3
  - Case 4: expected 4; actual 4
  - Case 5: expected 4; actual 4
  - Case 6: expected 3; actual 3
  - Case 7: expected 8; actual 8
  - Case 8: expected 5; actual 5
  - Case 9: expected 5; actual 5
  - Case 10: expected 5; actual 5
  - Case 11: expected 3; actual 3
  - Case 12: expected 4; actual 4
  - Case 13: expected 4; actual 4
  - Case 14: expected 3; actual 3
  - Case 15: expected 3; actual 3

## Part 2 — Problem
Count obstacle placements causing loops.

### Proposed solution / implementation approach
Try visited path cells except start, simulate tracking (position,direction) repeats.

Consider placing a wall only on an empty square, never at the guard's starting point. A wall not encountered by the unobstructed run cannot change it; if that route already loops, such off-route squares retain the loop. For each other wall candidate, override the affected transitions and detect a repeated full state.

### Expected outcome
In the custom map with a guard trapped in a one-cell chamber and three separate open squares, all 3 legal obstructions leave the guard looping.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 15 reproducible sample/custom case(s) passed; expected output(s): 0, 3, 0, 2, 0, 0, 3, 2, 1, 0, 0, 0, 0, 1, 2.
  - Case 1: expected 0; actual 0
  - Case 2: expected 3; actual 3
  - Case 3: expected 0; actual 0
  - Case 4: expected 2; actual 2
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 3; actual 3
  - Case 8: expected 2; actual 2
  - Case 9: expected 1; actual 1
  - Case 10: expected 0; actual 0
  - Case 11: expected 0; actual 0
  - Case 12: expected 0; actual 0
  - Case 13: expected 0; actual 0
  - Case 14: expected 1; actual 1
  - Case 15: expected 2; actual 2
- JavaScript: sample-tested — 15 reproducible sample/custom case(s) passed; expected output(s): 0, 3, 0, 2, 0, 0, 3, 2, 1, 0, 0, 0, 0, 1, 2.
  - Case 1: expected 0; actual 0
  - Case 2: expected 3; actual 3
  - Case 3: expected 0; actual 0
  - Case 4: expected 2; actual 2
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 3; actual 3
  - Case 8: expected 2; actual 2
  - Case 9: expected 1; actual 1
  - Case 10: expected 0; actual 0
  - Case 11: expected 0; actual 0
  - Case 12: expected 0; actual 0
  - Case 13: expected 0; actual 0
  - Case 14: expected 1; actual 1
  - Case 15: expected 2; actual 2
- C++: sample-tested — 15 reproducible sample/custom case(s) passed; expected output(s): 0, 3, 0, 2, 0, 0, 3, 2, 1, 0, 0, 0, 0, 1, 2.
  - Case 1: expected 0; actual 0
  - Case 2: expected 3; actual 3
  - Case 3: expected 0; actual 0
  - Case 4: expected 2; actual 2
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 3; actual 3
  - Case 8: expected 2; actual 2
  - Case 9: expected 1; actual 1
  - Case 10: expected 0; actual 0
  - Case 11: expected 0; actual 0
  - Case 12: expected 0; actual 0
  - Case 13: expected 0; actual 0
  - Case 14: expected 1; actual 1
  - Case 15: expected 2; actual 2

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
