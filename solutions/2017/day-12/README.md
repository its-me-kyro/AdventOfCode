# 2017 · Day 12: Digital Plumber

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/12

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Some programs cannot reach one another over their communication pipes. Reconstruct the village groups from the recorded links.

## Part 1 — Problem
Find size of component containing zero.

### Proposed solution / implementation approach
Build adjacency and BFS from zero.

Store each pipe in both directions. Starting from program zero, follow links only to previously unvisited nodes. The count of visited vertices is the size of the group containing zero.

### Expected outcome
The published seven-node example puts six programs in the group containing zero.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 6, 4, 0.
  - Case 1: expected 6; actual 6
  - Case 2: expected 4; actual 4
  - Case 3: expected 0; actual 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 6, 4, 0.
  - Case 1: expected 6; actual 6
  - Case 2: expected 4; actual 4
  - Case 3: expected 0; actual 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 6, 4, 0.
  - Case 1: expected 6; actual 6
  - Case 2: expected 4; actual 4
  - Case 3: expected 0; actual 0

## Part 2 — Problem
Count all connected components.

### Proposed solution / implementation approach
Repeat BFS from every unvisited vertex.

Keep one visited set and start a traversal from each vertex not yet visited. Each such traversal discovers exactly one component, whether it contains many nodes or one self-linked program.

### Expected outcome
The same example contains two groups.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 2, 3, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 3; actual 3
  - Case 3: expected 2; actual 2
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 2, 3, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 3; actual 3
  - Case 3: expected 2; actual 2
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 2, 3, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 3; actual 3
  - Case 3: expected 2; actual 2

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
