# 2019 · Day 06: Universal Orbit Map

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/6

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Navigation information describes which objects orbit one another. First count relationships in the map, then work out how to rendezvous.

## Part 1 — Problem
Count direct and indirect orbits.

### Proposed solution / implementation approach
Build child-to-parent map and memoize depth from COM.

Build the orbit graph and breadth-first search from COM. A body's depth counts its direct and indirect orbits, so summing depths gives the checksum.

### Expected outcome
The published orbit-map example yields a checksum of 42.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 42, 11, 5.
  - Case 1: expected 42; actual 42
  - Case 2: expected 11; actual 11
  - Case 3: expected 5; actual 5
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 42, 11, 5.
  - Case 1: expected 42; actual 42
  - Case 2: expected 11; actual 11
  - Case 3: expected 5; actual 5
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 42, 11, 5.
  - Case 1: expected 42; actual 42
  - Case 2: expected 11; actual 11
  - Case 3: expected 5; actual 5

## Part 2 — Problem
Find minimum transfers from YOU to SAN.

### Proposed solution / implementation approach
BFS between their parents in undirected orbit graph.

Begin from the object YOU orbits and end at the object SAN orbits. Follow links in either direction and use breadth-first search to find the fewest transfers.

### Expected outcome
The published rendezvous example needs 4 orbital transfers.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 4, 2, 0.
  - Case 1: expected 4; actual 4
  - Case 2: expected 2; actual 2
  - Case 3: expected 0; actual 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 4, 2, 0.
  - Case 1: expected 4; actual 4
  - Case 2: expected 2; actual 2
  - Case 3: expected 0; actual 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 4, 2, 0.
  - Case 1: expected 4; actual 4
  - Case 2: expected 2; actual 2
  - Case 3: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
