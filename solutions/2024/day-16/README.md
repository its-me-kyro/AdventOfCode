# 2024 · Day 16: Reindeer Maze

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/16

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The reindeer race has a maze with costly turns. You need both the cheapest score and the locations that feature in at least one optimal run.

## Part 1 — Problem
Find minimum score with turn cost 1000 and move cost one.

### Proposed solution / implementation approach
Dijkstra over position and heading starting east, separate rotation and forward edges.

Treat the same tile with different headings as different states. Start facing east, connect turns with cost 1000, and add forward movement at cost 1 only when the next tile is open. Dijkstra finds the minimal distance to any of the four possible headings at the goal.

### Expected outcome
A straight four-step eastward corridor costs 4. The same corridor facing away from the goal costs 2004.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 12 reproducible sample/custom case(s) passed; expected output(s): 1001, 4, 2004, 3008, -1, 2008, 1008, 2008, 1008, -1, 2008, -1.
  - Case 1: expected 1001; actual 1001
  - Case 2: expected 4; actual 4
  - Case 3: expected 2004; actual 2004
  - Case 4: expected 3008; actual 3008
  - Case 5: expected -1; actual -1
  - Case 6: expected 2008; actual 2008
  - Case 7: expected 1008; actual 1008
  - Case 8: expected 2008; actual 2008
  - Case 9: expected 1008; actual 1008
  - Case 10: expected -1; actual -1
  - Case 11: expected 2008; actual 2008
  - Case 12: expected -1; actual -1
- JavaScript: sample-tested — 12 reproducible sample/custom case(s) passed; expected output(s): 1001, 4, 2004, 3008, -1, 2008, 1008, 2008, 1008, -1, 2008, -1.
  - Case 1: expected 1001; actual 1001
  - Case 2: expected 4; actual 4
  - Case 3: expected 2004; actual 2004
  - Case 4: expected 3008; actual 3008
  - Case 5: expected -1; actual -1
  - Case 6: expected 2008; actual 2008
  - Case 7: expected 1008; actual 1008
  - Case 8: expected 2008; actual 2008
  - Case 9: expected 1008; actual 1008
  - Case 10: expected -1; actual -1
  - Case 11: expected 2008; actual 2008
  - Case 12: expected -1; actual -1
- C++: sample-tested — 12 reproducible sample/custom case(s) passed; expected output(s): 1001, 4, 2004, 3008, -1, 2008, 1008, 2008, 1008, -1, 2008, -1.
  - Case 1: expected 1001; actual 1001
  - Case 2: expected 4; actual 4
  - Case 3: expected 2004; actual 2004
  - Case 4: expected 3008; actual 3008
  - Case 5: expected -1; actual -1
  - Case 6: expected 2008; actual 2008
  - Case 7: expected 1008; actual 1008
  - Case 8: expected 2008; actual 2008
  - Case 9: expected 1008; actual 1008
  - Case 10: expected -1; actual -1
  - Case 11: expected 2008; actual 2008
  - Case 12: expected -1; actual -1

## Part 2 — Problem
Count tiles on any optimal route.

### Proposed solution / implementation approach
Compute forward/reverse distances and union positions with distances summing to optimum.

Run a second Dijkstra from all four goal headings over reversed edges. Reverse a move by stepping backward without changing heading; reversing a turn is just another turn. A state belongs to an optimal route exactly when its distance from the start plus its reverse distance equals the optimum. Deduplicate coordinates across headings.

### Expected outcome
The symmetric detour around the middle wall has two cheapest routes, with 18 distinct tiles across their union.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 12 reproducible sample/custom case(s) passed; expected output(s): 2, 5, 5, 18, 0, 18, 9, 17, 9, 0, 13, 0.
  - Case 1: expected 2; actual 2
  - Case 2: expected 5; actual 5
  - Case 3: expected 5; actual 5
  - Case 4: expected 18; actual 18
  - Case 5: expected 0; actual 0
  - Case 6: expected 18; actual 18
  - Case 7: expected 9; actual 9
  - Case 8: expected 17; actual 17
  - Case 9: expected 9; actual 9
  - Case 10: expected 0; actual 0
  - Case 11: expected 13; actual 13
  - Case 12: expected 0; actual 0
- JavaScript: sample-tested — 12 reproducible sample/custom case(s) passed; expected output(s): 2, 5, 5, 18, 0, 18, 9, 17, 9, 0, 13, 0.
  - Case 1: expected 2; actual 2
  - Case 2: expected 5; actual 5
  - Case 3: expected 5; actual 5
  - Case 4: expected 18; actual 18
  - Case 5: expected 0; actual 0
  - Case 6: expected 18; actual 18
  - Case 7: expected 9; actual 9
  - Case 8: expected 17; actual 17
  - Case 9: expected 9; actual 9
  - Case 10: expected 0; actual 0
  - Case 11: expected 13; actual 13
  - Case 12: expected 0; actual 0
- C++: sample-tested — 12 reproducible sample/custom case(s) passed; expected output(s): 2, 5, 5, 18, 0, 18, 9, 17, 9, 0, 13, 0.
  - Case 1: expected 2; actual 2
  - Case 2: expected 5; actual 5
  - Case 3: expected 5; actual 5
  - Case 4: expected 18; actual 18
  - Case 5: expected 0; actual 0
  - Case 6: expected 18; actual 18
  - Case 7: expected 9; actual 9
  - Case 8: expected 17; actual 17
  - Case 9: expected 9; actual 9
  - Case 10: expected 0; actual 0
  - Case 11: expected 13; actual 13
  - Case 12: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
