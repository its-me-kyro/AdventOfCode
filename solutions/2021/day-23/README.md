# 2021 · Day 23: Amphipod

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/23

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A small burrow connects four home rooms through one hallway. Each kind of amphipod must be moved to its own room, but moving the heavier kinds costs more.

## Part 1 — Problem
Find minimum energy to organize rooms.

### Proposed solution / implementation approach
Dijkstra on hallway and rooms; generate legal moves and cost distance*type weight.

Treat each distinct layout as a graph vertex. Neighboring layouts come from legal moves: only the accessible occupant may leave a room, a hallway path must be clear, and an entering amphipod uses the deepest available spot in a compatible room. Correctly settled suffixes never need to leave. Dijkstra visits layouts in increasing energy cost, so the first fully organized layout has minimum total energy.

### Expected outcome
Published shallow burrow: the minimum energy is 12521. An already organized shallow burrow costs 0.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 12521, 0, 3.
  - Case 1: expected 12521; actual 12521
  - Case 2: expected 0; actual 0
  - Case 3: expected 3; actual 3
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 12521, 0, 3.
  - Case 1: expected 12521; actual 12521
  - Case 2: expected 0; actual 0
  - Case 3: expected 3; actual 3
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 12521, 0, 3.
  - Case 1: expected 12521; actual 12521
  - Case 2: expected 0; actual 0
  - Case 3: expected 3; actual 3

## Part 2 — Problem
Solve expanded rooms of depth four.

### Proposed solution / implementation approach
Use same state search with added rows and optional admissible heuristic.

Insert the two additional rows when the input describes the shallow burrow, then use the same shortest-path search on room depth four. Both hallway detours and direct room-to-room relocations are considered using their exact step counts.

### Expected outcome
Published expanded burrow: the minimum energy is 44169, whether the two middle rows are supplied or inserted by the solver.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 44169, 44169, 0, 70.
  - Case 1: expected 44169; actual 44169
  - Case 2: expected 44169; actual 44169
  - Case 3: expected 0; actual 0
  - Case 4: expected 70; actual 70
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 44169, 44169, 0, 70.
  - Case 1: expected 44169; actual 44169
  - Case 2: expected 44169; actual 44169
  - Case 3: expected 0; actual 0
  - Case 4: expected 70; actual 70
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 44169, 44169, 0, 70.
  - Case 1: expected 44169; actual 44169
  - Case 2: expected 44169; actual 44169
  - Case 3: expected 0; actual 0
  - Case 4: expected 70; actual 70

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
