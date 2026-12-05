# 2024 · Day 18: RAM Run

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/18

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
You are crossing a region of computer memory as falling bytes make individual cells unusable. The incoming list identifies the falls in time order.

## Part 1 — Problem
Find shortest path after specified bytes fall.

### Proposed solution / implementation approach
BFS from origin to target avoiding first N blocked cells.

After the first required number of bytes, put every affected coordinate into a blocked set. Breadth-first search moves to the four neighbors of each traversable cell, giving the shortest path in unit steps. If either endpoint is blocked, the answer is unreachable.

### Expected outcome
The 7×7 test after 12 bytes takes 22 steps. Run with --size 7 --bytes 12.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 22, 4, 4, -1, 0, 6, 8, 8, 8, 8, 8.
  - Case 1: expected 22; actual 22; arguments: --size 7 --bytes 12
  - Case 2: expected 4; actual 4; arguments: --size 3 --bytes 2
  - Case 3: expected 4; actual 4; arguments: --size 3 --bytes 0
  - Case 4: expected -1; actual -1; arguments: --size 3 --bytes 4
  - Case 5: expected 0; actual 0; arguments: --size 1 --bytes 0
  - Case 6: expected 6; actual 6; arguments: --size 4 --bytes 50
  - Case 7: expected 8; actual 8; arguments: --size 5 --bytes 1
  - Case 8: expected 8; actual 8; arguments: --size 5 --bytes 2
  - Case 9: expected 8; actual 8; arguments: --size 5 --bytes 3
  - Case 10: expected 8; actual 8; arguments: --size 5 --bytes 4
  - Case 11: expected 8; actual 8; arguments: --size 5 --bytes 5
- JavaScript: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 22, 4, 4, -1, 0, 6, 8, 8, 8, 8, 8.
  - Case 1: expected 22; actual 22; arguments: --size 7 --bytes 12
  - Case 2: expected 4; actual 4; arguments: --size 3 --bytes 2
  - Case 3: expected 4; actual 4; arguments: --size 3 --bytes 0
  - Case 4: expected -1; actual -1; arguments: --size 3 --bytes 4
  - Case 5: expected 0; actual 0; arguments: --size 1 --bytes 0
  - Case 6: expected 6; actual 6; arguments: --size 4 --bytes 50
  - Case 7: expected 8; actual 8; arguments: --size 5 --bytes 1
  - Case 8: expected 8; actual 8; arguments: --size 5 --bytes 2
  - Case 9: expected 8; actual 8; arguments: --size 5 --bytes 3
  - Case 10: expected 8; actual 8; arguments: --size 5 --bytes 4
  - Case 11: expected 8; actual 8; arguments: --size 5 --bytes 5
- C++: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 22, 4, 4, -1, 0, 6, 8, 8, 8, 8, 8.
  - Case 1: expected 22; actual 22; arguments: --size 7 --bytes 12
  - Case 2: expected 4; actual 4; arguments: --size 3 --bytes 2
  - Case 3: expected 4; actual 4; arguments: --size 3 --bytes 0
  - Case 4: expected -1; actual -1; arguments: --size 3 --bytes 4
  - Case 5: expected 0; actual 0; arguments: --size 1 --bytes 0
  - Case 6: expected 6; actual 6; arguments: --size 4 --bytes 50
  - Case 7: expected 8; actual 8; arguments: --size 5 --bytes 1
  - Case 8: expected 8; actual 8; arguments: --size 5 --bytes 2
  - Case 9: expected 8; actual 8; arguments: --size 5 --bytes 3
  - Case 10: expected 8; actual 8; arguments: --size 5 --bytes 4
  - Case 11: expected 8; actual 8; arguments: --size 5 --bytes 5

## Part 2 — Problem
Find first byte disconnecting target.

### Proposed solution / implementation approach
Binary search monotone reachable prefix length using BFS or reverse union-find.

Reachability can only decrease as the prefix of falling bytes grows. Binary search for the first prefix whose path no longer exists. Return the original coordinate at that prefix’s last index, rather than a coordinate inferred from a deduplicated set.

### Expected outcome
The same list loses its route on byte 6,1, with --size 7.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 6,1, 1,2, 2,2, 0,0, 0,0, none, 4,4, 4,4, 4,4, 4,2, 3,3.
  - Case 1: expected 6,1; actual 6,1; arguments: --size 7
  - Case 2: expected 1,2; actual 1,2; arguments: --size 3
  - Case 3: expected 2,2; actual 2,2; arguments: --size 3
  - Case 4: expected 0,0; actual 0,0; arguments: --size 3
  - Case 5: expected 0,0; actual 0,0; arguments: --size 1
  - Case 6: expected none; actual none; arguments: --size 4
  - Case 7: expected 4,4; actual 4,4; arguments: --size 5
  - Case 8: expected 4,4; actual 4,4; arguments: --size 5
  - Case 9: expected 4,4; actual 4,4; arguments: --size 5
  - Case 10: expected 4,2; actual 4,2; arguments: --size 5
  - Case 11: expected 3,3; actual 3,3; arguments: --size 5
- JavaScript: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 6,1, 1,2, 2,2, 0,0, 0,0, none, 4,4, 4,4, 4,4, 4,2, 3,3.
  - Case 1: expected 6,1; actual 6,1; arguments: --size 7
  - Case 2: expected 1,2; actual 1,2; arguments: --size 3
  - Case 3: expected 2,2; actual 2,2; arguments: --size 3
  - Case 4: expected 0,0; actual 0,0; arguments: --size 3
  - Case 5: expected 0,0; actual 0,0; arguments: --size 1
  - Case 6: expected none; actual none; arguments: --size 4
  - Case 7: expected 4,4; actual 4,4; arguments: --size 5
  - Case 8: expected 4,4; actual 4,4; arguments: --size 5
  - Case 9: expected 4,4; actual 4,4; arguments: --size 5
  - Case 10: expected 4,2; actual 4,2; arguments: --size 5
  - Case 11: expected 3,3; actual 3,3; arguments: --size 5
- C++: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 6,1, 1,2, 2,2, 0,0, 0,0, none, 4,4, 4,4, 4,4, 4,2, 3,3.
  - Case 1: expected 6,1; actual 6,1; arguments: --size 7
  - Case 2: expected 1,2; actual 1,2; arguments: --size 3
  - Case 3: expected 2,2; actual 2,2; arguments: --size 3
  - Case 4: expected 0,0; actual 0,0; arguments: --size 3
  - Case 5: expected 0,0; actual 0,0; arguments: --size 1
  - Case 6: expected none; actual none; arguments: --size 4
  - Case 7: expected 4,4; actual 4,4; arguments: --size 5
  - Case 8: expected 4,4; actual 4,4; arguments: --size 5
  - Case 9: expected 4,4; actual 4,4; arguments: --size 5
  - Case 10: expected 4,2; actual 4,2; arguments: --size 5
  - Case 11: expected 3,3; actual 3,3; arguments: --size 5

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
