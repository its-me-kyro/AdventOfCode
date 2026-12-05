# 2016 · Day 13: A Maze of Twisty Little Cubicles

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/13

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
An office floor is laid out as a repeating-looking maze of cubicles. A designer number determines which locations can be entered, so the route can be planned without a printed map.

## Part 1 — Problem
Find shortest path to target in formula-generated maze.

### Proposed solution / implementation approach
Use BFS over nonnegative coordinates; determine open cells by parity of formula bit count.

Generate the four neighboring coordinates of each reached location. Discard negative coordinates and use the parity of the set bits in the formula value to distinguish walls from open cells. Because each move costs one step, the first visit to the target in a breadth-first traversal is shortest.

### Expected outcome
Official example: favorite number 10 reaches (7,4) in 11 steps. Run with --target 7 4.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 11, 0, 74.
  - Case 1: expected 11; actual 11; arguments: --target 7 4
  - Case 2: expected 0; actual 0; arguments: --target 1 1
  - Case 3: expected 74; actual 74
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 11, 0, 74.
  - Case 1: expected 11; actual 11; arguments: --target 7 4
  - Case 2: expected 0; actual 0; arguments: --target 1 1
  - Case 3: expected 74; actual 74
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 11, 0, 74.
  - Case 1: expected 11; actual 11; arguments: --target 7 4
  - Case 2: expected 0; actual 0; arguments: --target 1 1
  - Case 3: expected 74; actual 74

## Part 2 — Problem
Count locations reachable within 50 steps.

### Proposed solution / implementation approach
Bound BFS at distance 50 and count visited nodes.

Run the same search, but keep every reachable coordinate and do not expand nodes at the step limit. A visited set prevents two paths from double-counting a location. Include the starting location because it can be reached in zero steps.

### Expected outcome
A separate frontier calculation for favorite number 10 reaches 151 locations within the default 50 steps.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 151, 5, 1.
  - Case 1: expected 151; actual 151
  - Case 2: expected 5; actual 5; arguments: --steps 2
  - Case 3: expected 1; actual 1; arguments: --steps 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 151, 5, 1.
  - Case 1: expected 151; actual 151
  - Case 2: expected 5; actual 5; arguments: --steps 2
  - Case 3: expected 1; actual 1; arguments: --steps 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 151, 5, 1.
  - Case 1: expected 151; actual 151
  - Case 2: expected 5; actual 5; arguments: --steps 2
  - Case 3: expected 1; actual 1; arguments: --steps 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
