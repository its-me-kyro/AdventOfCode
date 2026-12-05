# 2016 · Day 11: Radioisotope Thermoelectric Generators

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/11

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The facility has equipment split across four floors. Before it can be assembled, the matched parts need to share a tiny elevator without exposing unprotected chips to other generators.

## Part 1 — Problem
Move all generators and chips to top floor safely.

### Proposed solution / implementation approach
BFS or A* on canonical sorted generator/chip floor pairs and elevator position; reject unsafe states.

Store the elevator floor and a sorted list of generator-chip floor pairs. Renaming elements cannot change whether a move is legal, so configurations that differ only by names share a state key. Enumerate every one- and two-item trip to adjacent floors, keeping moves that leave every exposed chip matched. Breadth-first traversal returns the smallest distance at the first goal.

### Expected outcome
The official two-element sample needs at least 11 trips.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 11, 3, 11.
  - Case 1: expected 11; actual 11
  - Case 2: expected 3; actual 3
  - Case 3: expected 11; actual 11
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 11, 3, 11.
  - Case 1: expected 11; actual 11
  - Case 2: expected 3; actual 3
  - Case 3: expected 11; actual 11
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 11, 3, 11.
  - Case 1: expected 11; actual 11
  - Case 2: expected 3; actual 3
  - Case 3: expected 11; actual 11

## Part 2 — Problem
Add two more element pairs.

### Proposed solution / implementation approach
Reuse canonical state search with additional pairs and an admissible transport heuristic.

Append two complete pairs on the bottom floor and run exactly the same search. The search still generates every safe load and direction, and the canonical key folds equivalent renamed pairs together, keeping the larger state space practical.

### Expected outcome
One matched pair on the ground floor plus the two default extra pairs needs 27 trips, cross-checked by a labelled-state search.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 27, 35, 11.
  - Case 1: expected 27; actual 27
  - Case 2: expected 35; actual 35
  - Case 3: expected 11; actual 11; arguments: --extra-pairs 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 27, 35, 11.
  - Case 1: expected 27; actual 27
  - Case 2: expected 35; actual 35
  - Case 3: expected 11; actual 11; arguments: --extra-pairs 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 27, 35, 11.
  - Case 1: expected 27; actual 27
  - Case 2: expected 35; actual 35
  - Case 3: expected 11; actual 11; arguments: --extra-pairs 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
