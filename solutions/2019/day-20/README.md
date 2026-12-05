# 2019 · Day 20: Donut Maze

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/20

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A maze is interrupted by pairs of named portals. The recursive version treats a trip through a portal as movement between levels of the same maze.

## Part 1 — Problem
Find shortest path through paired portals.

### Proposed solution / implementation approach
Parse portal labels and entrances, BFS with portal edges.

Read the pair of adjacent letters from each portal entrance, and connect every matched pair by a one-step edge. A breadth-first search from AA to ZZ then handles both ordinary floor steps and portal jumps.

### Expected outcome
The compact maze example with three portal pairs has shortest route 23.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 23, 4, -1.
  - Case 1: expected 23; actual 23
  - Case 2: expected 4; actual 4
  - Case 3: expected -1; actual -1
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 23, 4, -1.
  - Case 1: expected 23; actual 23
  - Case 2: expected 4; actual 4
  - Case 3: expected -1; actual -1
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 23, 4, -1.
  - Case 1: expected 23; actual 23
  - Case 2: expected 4; actual 4
  - Case 3: expected -1; actual -1

## Part 2 — Problem
Use recursive levels.

### Proposed solution / implementation approach
BFS on position and level; inner increases, outer decreases, AA/ZZ only at zero.

Flood-fill exterior blank space to identify outer portal ends. The search state includes depth: an inner portal goes down one level and an outer portal goes back up. AA and ZZ are usable only at depth zero. Repeats of the same boundary pair at nested positive levels bound the depth needed for an optimal route.

### Expected outcome
The same maze has shortest recursive route 26 when level restrictions apply.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 26, 4, -1.
  - Case 1: expected 26; actual 26
  - Case 2: expected 4; actual 4
  - Case 3: expected -1; actual -1
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 26, 4, -1.
  - Case 1: expected 26; actual 26
  - Case 2: expected 4; actual 4
  - Case 3: expected -1; actual -1
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 26, 4, -1.
  - Case 1: expected 26; actual 26
  - Case 2: expected 4; actual 4
  - Case 3: expected -1; actual -1

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
