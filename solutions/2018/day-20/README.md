# 2018 · Day 20: A Regular Map

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/20

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Route notes describe a network of rooms at the North Pole. Branches represent several possible routes, and different routes may use the same door.

## Part 1 — Problem
Find farthest room distance from regex route.

### Proposed solution / implementation approach
Parse branches using stack of start/end position sets, add undirected doors.

Keep every current room as a set. Opening a branch saves the starting set, alternatives restart from that set, and a closing parenthesis combines all endpoints. Each move adds undirected doors. Breadth-first search then measures shortest distances from the start.

### Expected outcome
A route that moves west, north, and east has a farthest room three doors away.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 3, 10, 18, 2, 2, 0.
  - Case 1: expected 3; actual 3
  - Case 2: expected 10; actual 10
  - Case 3: expected 18; actual 18
  - Case 4: expected 2; actual 2
  - Case 5: expected 2; actual 2
  - Case 6: expected 0; actual 0
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 3, 10, 18, 2, 2, 0.
  - Case 1: expected 3; actual 3
  - Case 2: expected 10; actual 10
  - Case 3: expected 18; actual 18
  - Case 4: expected 2; actual 2
  - Case 5: expected 2; actual 2
  - Case 6: expected 0; actual 0
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 3, 10, 18, 2, 2, 0.
  - Case 1: expected 3; actual 3
  - Case 2: expected 10; actual 10
  - Case 3: expected 18; actual 18
  - Case 4: expected 2; actual 2
  - Case 5: expected 2; actual 2
  - Case 6: expected 0; actual 0

## Part 2 — Problem
Count rooms at least 1000 doors away.

### Proposed solution / implementation approach
BFS from origin and count qualifying distances.

Use the same constructed door graph and shortest distances. Count rooms at or above 1,000 doors rather than looking at the longest route string.

### Expected outcome
A straight route of 1,001 northward moves has two rooms at least 1,000 doors away.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 2, 4, 1, 0, 2.
  - Case 1: expected 2; actual 2; arguments: --threshold 2
  - Case 2: expected 4; actual 4; arguments: --threshold 1
  - Case 3: expected 1; actual 1; arguments: --threshold 2
  - Case 4: expected 0; actual 0
  - Case 5: expected 2; actual 2
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 2, 4, 1, 0, 2.
  - Case 1: expected 2; actual 2; arguments: --threshold 2
  - Case 2: expected 4; actual 4; arguments: --threshold 1
  - Case 3: expected 1; actual 1; arguments: --threshold 2
  - Case 4: expected 0; actual 0
  - Case 5: expected 2; actual 2
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 2, 4, 1, 0, 2.
  - Case 1: expected 2; actual 2; arguments: --threshold 2
  - Case 2: expected 4; actual 4; arguments: --threshold 1
  - Case 3: expected 1; actual 1; arguments: --threshold 2
  - Case 4: expected 0; actual 0
  - Case 5: expected 2; actual 2

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
