# 2025 · Day 07: Laboratories

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2025/day/7

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A teleporter strands you in a research room. Diagnose its faulty beam manifold by following the routes and branches through the splitter diagram.

## Part 1 — Problem
Count beam splits through tachyon manifold.

### Proposed solution / implementation approach
Track reachable beam columns row by row; at splitter branch left/right and count split once per reached splitter.

Move a set of reachable beam columns row by row. If a reached cell is a splitter, count it once and send beams to its left and right.

### Expected outcome
The first custom splitter layout with one start and three splitters: 3. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 4.
  - Case 1: expected 3; actual 3
  - Case 2: expected 4; actual 4
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 4.
  - Case 1: expected 3; actual 3
  - Case 2: expected 4; actual 4
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 4.
  - Case 1: expected 3; actual 3
  - Case 2: expected 4; actual 4

## Part 2 — Problem
Count quantum timelines.

### Proposed solution / implementation approach
Propagate integer multiplicities instead of sets; each splitter distributes its count to both successors.

Replace the set with a map of column to timeline count. When several routes meet, add their counts; each reached splitter passes the full count to both branches.

### Expected outcome
The first custom splitter layout with one start and three splitters: 4. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 6.
  - Case 1: expected 4; actual 4
  - Case 2: expected 6; actual 6
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 6.
  - Case 1: expected 4; actual 4
  - Case 2: expected 6; actual 6
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 6.
  - Case 1: expected 4; actual 4
  - Case 2: expected 6; actual 6

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
