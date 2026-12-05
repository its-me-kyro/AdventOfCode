# 2020 · Day 12: Rain Risk

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/12

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The ferry’s navigation list can steer the ship directly or move a marker relative to it. The second interpretation changes what the same instructions do.

## Part 1 — Problem
Find ship Manhattan distance with direct movement.

### Proposed solution / implementation approach
Track heading and position, rotate by quarter turns.

Track the ship’s position and an east-facing heading. Cardinal moves translate the ship, turns rotate the heading by quarter turns, and forward commands move along the heading. Return the Manhattan distance from the start.

### Expected outcome
The sample moves end 17 east and 8 south, giving Manhattan distance 25.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 25.
  - Case 1: expected 25; actual 25
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 25.
  - Case 1: expected 25; actual 25
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 25.
  - Case 1: expected 25; actual 25

## Part 2 — Problem
Use waypoint-relative movement.

### Proposed solution / implementation approach
Rotate waypoint vector for L/R and add multiples to ship for F.

Track a waypoint initially ten units east and one north of the ship. Cardinal moves and turns change the waypoint’s relative vector, while forward commands move the ship by a multiple of that vector without changing the vector itself. Return the Manhattan distance.

### Expected outcome
Using the waypoint, the same sample ends 214 east and 72 south, giving Manhattan distance 286.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 286.
  - Case 1: expected 286; actual 286
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 286.
  - Case 1: expected 286; actual 286
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 286.
  - Case 1: expected 286; actual 286

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
