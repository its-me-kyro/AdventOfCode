# 2023 · Day 23: A Long Walk

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/23

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
After descending from the island above, the hikers follow a network of trails from the northern entrance to the southern exit. They want the longest route that never revisits a tile, first with icy downhill arrows and then without their movement restriction.

## Part 1 — Problem
Find longest simple hike with slopes.

### Proposed solution / implementation approach
Compress degree-two corridors into weighted graph respecting slope directions; DFS simple paths.

Mark the entrance, exit, and cells with other than two trail neighbors as junctions. Follow each prospective corridor in both orientations separately: a slope constrains the step leaving that cell, so a directed corridor may exist in only one direction. Store its length and run a simple-path search across junctions, skipping a branch if the exit is no longer reachable without revisiting one.

### Expected outcome
The public hiking-map example gives 94; the independent single-corridor fixture gives 6.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 12 reproducible sample/custom case(s) passed; expected output(s): 6, 6, 8, 10, 10, 12, 10, 10, 8, 12, 10, 8.
  - Case 1: expected 6; actual 6
  - Case 2: expected 6; actual 6
  - Case 3: expected 8; actual 8
  - Case 4: expected 10; actual 10
  - Case 5: expected 10; actual 10
  - Case 6: expected 12; actual 12
  - Case 7: expected 10; actual 10
  - Case 8: expected 10; actual 10
  - Case 9: expected 8; actual 8
  - Case 10: expected 12; actual 12
  - Case 11: expected 10; actual 10
  - Case 12: expected 8; actual 8
- JavaScript: sample-tested — 12 reproducible sample/custom case(s) passed; expected output(s): 6, 6, 8, 10, 10, 12, 10, 10, 8, 12, 10, 8.
  - Case 1: expected 6; actual 6
  - Case 2: expected 6; actual 6
  - Case 3: expected 8; actual 8
  - Case 4: expected 10; actual 10
  - Case 5: expected 10; actual 10
  - Case 6: expected 12; actual 12
  - Case 7: expected 10; actual 10
  - Case 8: expected 10; actual 10
  - Case 9: expected 8; actual 8
  - Case 10: expected 12; actual 12
  - Case 11: expected 10; actual 10
  - Case 12: expected 8; actual 8
- C++: sample-tested — 12 reproducible sample/custom case(s) passed; expected output(s): 6, 6, 8, 10, 10, 12, 10, 10, 8, 12, 10, 8.
  - Case 1: expected 6; actual 6
  - Case 2: expected 6; actual 6
  - Case 3: expected 8; actual 8
  - Case 4: expected 10; actual 10
  - Case 5: expected 10; actual 10
  - Case 6: expected 12; actual 12
  - Case 7: expected 10; actual 10
  - Case 8: expected 10; actual 10
  - Case 9: expected 8; actual 8
  - Case 10: expected 12; actual 12
  - Case 11: expected 10; actual 10
  - Case 12: expected 8; actual 8

## Part 2 — Problem
Ignore slopes.

### Proposed solution / implementation approach
Build undirected compressed graph and DFS with visited nodes and pruning.

Treat every slope as ordinary trail, then rebuild the same junction graph. Corridor interiors are disjoint; traversing two conflicting corridor interiors would first revisit a junction. Search the weighted graph for the longest route and preserve parallel corridors, which can have different lengths.

### Expected outcome
With slopes ignored, the public hiking-map example gives 154; the independent single-corridor fixture still gives 6.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 12 reproducible sample/custom case(s) passed; expected output(s): 6, 6, 12, 14, 12, 14, 14, 12, 14, 14, 12, 10.
  - Case 1: expected 6; actual 6
  - Case 2: expected 6; actual 6
  - Case 3: expected 12; actual 12
  - Case 4: expected 14; actual 14
  - Case 5: expected 12; actual 12
  - Case 6: expected 14; actual 14
  - Case 7: expected 14; actual 14
  - Case 8: expected 12; actual 12
  - Case 9: expected 14; actual 14
  - Case 10: expected 14; actual 14
  - Case 11: expected 12; actual 12
  - Case 12: expected 10; actual 10
- JavaScript: sample-tested — 12 reproducible sample/custom case(s) passed; expected output(s): 6, 6, 12, 14, 12, 14, 14, 12, 14, 14, 12, 10.
  - Case 1: expected 6; actual 6
  - Case 2: expected 6; actual 6
  - Case 3: expected 12; actual 12
  - Case 4: expected 14; actual 14
  - Case 5: expected 12; actual 12
  - Case 6: expected 14; actual 14
  - Case 7: expected 14; actual 14
  - Case 8: expected 12; actual 12
  - Case 9: expected 14; actual 14
  - Case 10: expected 14; actual 14
  - Case 11: expected 12; actual 12
  - Case 12: expected 10; actual 10
- C++: sample-tested — 12 reproducible sample/custom case(s) passed; expected output(s): 6, 6, 12, 14, 12, 14, 14, 12, 14, 14, 12, 10.
  - Case 1: expected 6; actual 6
  - Case 2: expected 6; actual 6
  - Case 3: expected 12; actual 12
  - Case 4: expected 14; actual 14
  - Case 5: expected 12; actual 12
  - Case 6: expected 14; actual 14
  - Case 7: expected 14; actual 14
  - Case 8: expected 12; actual 12
  - Case 9: expected 14; actual 14
  - Case 10: expected 14; actual 14
  - Case 11: expected 12; actual 12
  - Case 12: expected 10; actual 10

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
