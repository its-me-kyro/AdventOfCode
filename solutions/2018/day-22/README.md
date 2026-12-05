# 2018 · Day 22: Mode Maze

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/22

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A rescue route crosses a cave whose rocky, wet, and narrow regions determine which equipment works in each place.

## Part 1 — Problem
Compute risk level in target rectangle.

### Proposed solution / implementation approach
Memoize erosion levels from geologic index and sum region types.

Compute erosion levels from the geologic index, treating the mouth and target as special coordinates. Region risk is the erosion level modulo three. Sum it across the inclusive target rectangle.

### Expected outcome
The cave of depth 510 with target (10,10) has total risk 114.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 114, 0, 0.
  - Case 1: expected 114; actual 114
  - Case 2: expected 0; actual 0
  - Case 3: expected 0; actual 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 114, 0, 0.
  - Case 1: expected 114; actual 114
  - Case 2: expected 0; actual 0
  - Case 3: expected 0; actual 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 114, 0, 0.
  - Case 1: expected 114; actual 114
  - Case 2: expected 0; actual 0
  - Case 3: expected 0; actual 0

## Part 2 — Problem
Find shortest rescue time using equipment restrictions.

### Proposed solution / implementation approach
Dijkstra/A* on coordinate and tool, switch cost seven and movement cost one.

Search states consisting of a coordinate and equipped tool. A move costs one and a legal equipment change costs seven. Manhattan distance plus a necessary final torch change never overestimates rescue time, allowing exact A* without an arbitrary coordinate bound.

### Expected outcome
The same cave and target require 45 minutes with a torch at the destination.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 45, 0, 1.
  - Case 1: expected 45; actual 45
  - Case 2: expected 0; actual 0
  - Case 3: expected 1; actual 1
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 45, 0, 1.
  - Case 1: expected 45; actual 45
  - Case 2: expected 0; actual 0
  - Case 3: expected 1; actual 1
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 45, 0, 1.
  - Case 1: expected 45; actual 45
  - Case 2: expected 0; actual 0
  - Case 3: expected 1; actual 1

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
