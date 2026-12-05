# 2023 · Day 17: Clumsy Crucible

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/17

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A vehicle carrying hot cargo must reach the far corner of a city without absorbing too much heat. Ordinary and ultra crucibles have different restrictions on how long they must travel straight.

## Part 1 — Problem
Find minimum heat loss under straight-run limit three.

### Proposed solution / implementation approach
Dijkstra with position, direction, run length; disallow reverse and fourth straight step.

Use Dijkstra’s algorithm over position, heading, and consecutive steps in that heading. Entering a cell adds its listed loss. Opposite-direction moves and runs longer than three are illegal, so the cheapest legal finalized arrival is optimal.

### Expected outcome
The published heat-loss map gives a minimum of 102.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 102, 0, 9, -1, 13, 0, 27, 30, 29.
  - Case 1: expected 102; actual 102
  - Case 2: expected 0; actual 0
  - Case 3: expected 9; actual 9
  - Case 4: expected -1; actual -1
  - Case 5: expected 13; actual 13
  - Case 6: expected 0; actual 0
  - Case 7: expected 27; actual 27
  - Case 8: expected 30; actual 30
  - Case 9: expected 29; actual 29
- JavaScript: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 102, 0, 9, -1, 13, 0, 27, 30, 29.
  - Case 1: expected 102; actual 102
  - Case 2: expected 0; actual 0
  - Case 3: expected 9; actual 9
  - Case 4: expected -1; actual -1
  - Case 5: expected 13; actual 13
  - Case 6: expected 0; actual 0
  - Case 7: expected 27; actual 27
  - Case 8: expected 30; actual 30
  - Case 9: expected 29; actual 29
- C++: sample-tested — 9 reproducible sample/custom case(s) passed; expected output(s): 102, 0, 9, -1, 13, 0, 27, 30, 29.
  - Case 1: expected 102; actual 102
  - Case 2: expected 0; actual 0
  - Case 3: expected 9; actual 9
  - Case 4: expected -1; actual -1
  - Case 5: expected 13; actual 13
  - Case 6: expected 0; actual 0
  - Case 7: expected 27; actual 27
  - Case 8: expected 30; actual 30
  - Case 9: expected 29; actual 29

## Part 2 — Problem
Require straight runs 4–10 before turns/stopping.

### Proposed solution / implementation approach
Use modified transition constraints and enforce minimum at goal.

Keep the same state but require at least four steps before turning or stopping and no more than ten steps in one direction. Reaching the destination with fewer than four steps since the last turn is not a valid endpoint.

### Expected outcome
The same map with the ultra-crucible rules gives 94. The separate published stopping-constraint example gives 71.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 94, 71, 0, -1, 14, -1, 0, 34, 34, 37.
  - Case 1: expected 94; actual 94
  - Case 2: expected 71; actual 71
  - Case 3: expected 0; actual 0
  - Case 4: expected -1; actual -1
  - Case 5: expected 14; actual 14
  - Case 6: expected -1; actual -1
  - Case 7: expected 0; actual 0
  - Case 8: expected 34; actual 34
  - Case 9: expected 34; actual 34
  - Case 10: expected 37; actual 37
- JavaScript: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 94, 71, 0, -1, 14, -1, 0, 34, 34, 37.
  - Case 1: expected 94; actual 94
  - Case 2: expected 71; actual 71
  - Case 3: expected 0; actual 0
  - Case 4: expected -1; actual -1
  - Case 5: expected 14; actual 14
  - Case 6: expected -1; actual -1
  - Case 7: expected 0; actual 0
  - Case 8: expected 34; actual 34
  - Case 9: expected 34; actual 34
  - Case 10: expected 37; actual 37
- C++: sample-tested — 10 reproducible sample/custom case(s) passed; expected output(s): 94, 71, 0, -1, 14, -1, 0, 34, 34, 37.
  - Case 1: expected 94; actual 94
  - Case 2: expected 71; actual 71
  - Case 3: expected 0; actual 0
  - Case 4: expected -1; actual -1
  - Case 5: expected 14; actual 14
  - Case 6: expected -1; actual -1
  - Case 7: expected 0; actual 0
  - Case 8: expected 34; actual 34
  - Case 9: expected 34; actual 34
  - Case 10: expected 37; actual 37

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
