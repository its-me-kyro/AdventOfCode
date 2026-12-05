# 2019 · Day 15: Oxygen System

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/15

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
An oxygen system needs to be located inside a damaged section of the spacecraft. A repair droid can probe passages, but the crew does not have a map.

## Part 1 — Problem
Find shortest path to oxygen system.

### Proposed solution / implementation approach
Explore maze by cloning VM state or DFS with reverse moves; BFS on mapped cells.

Breadth-first search from the origin, saving a copy of the suspended Intcode state for every newly reached open cell. For each direction, clone that state before sending the command, then interpret the returned status as wall, open corridor, or oxygen system. The first discovery distance is minimal because the queue explores in depth order.

### Expected outcome
In a generated maze with a horizontal corridor and a branch, the droid finds oxygen 3 moves from the origin.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 3.
  - Case 1: expected 3; actual 3
  - Case 2: expected 3; actual 3
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 3.
  - Case 1: expected 3; actual 3
  - Case 2: expected 3; actual 3
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 3.
  - Case 1: expected 3; actual 3
  - Case 2: expected 3; actual 3

## Part 2 — Problem
Find oxygen fill time.

### Proposed solution / implementation approach
BFS from oxygen and take maximum distance.

After mapping every reachable passage, start a new breadth-first search at the oxygen system. A cell’s shortest distance is the minute when it is first filled, so the largest such distance is the time needed to fill the explored section.

### Expected outcome
With oxygen filling that same generated maze, the farthest open tile is reached in 5 minutes.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 5, 3.
  - Case 1: expected 5; actual 5
  - Case 2: expected 3; actual 3
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 5, 3.
  - Case 1: expected 5; actual 5
  - Case 2: expected 3; actual 3
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 5, 3.
  - Case 1: expected 5; actual 5
  - Case 2: expected 3; actual 3

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
