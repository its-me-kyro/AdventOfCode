# 2021 · Day 17: Trick Shot

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/17

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A probe must be launched so it passes through a rectangular target area below the submarine. Drag slows horizontal motion and gravity changes the vertical velocity each step.

## Part 1 — Problem
Find maximum height of trajectory hitting target.

### Proposed solution / implementation approach
Enumerate bounded velocities or use triangular height for negative target y.

For a target strictly below zero, upward shots return to y=0 with the next downward step of size one more than the initial vertical velocity. That gives a finite upper bound of −ymin−1. Simulate every feasible horizontal velocity and all vertical velocities within the derived range, retaining the largest triangular peak among successful shots.

### Expected outcome
For x=20..30 and y=−10..−5, the highest successful trajectory reaches 45.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 45, 45, 6, 0, 0.
  - Case 1: expected 45; actual 45
  - Case 2: expected 45; actual 45
  - Case 3: expected 6; actual 6
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 45, 45, 6, 0, 0.
  - Case 1: expected 45; actual 45
  - Case 2: expected 45; actual 45
  - Case 3: expected 6; actual 6
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 45, 45, 6, 0, 0.
  - Case 1: expected 45; actual 45
  - Case 2: expected 45; actual 45
  - Case 3: expected 6; actual 6
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0

## Part 2 — Problem
Count valid initial velocities.

### Proposed solution / implementation approach
Simulate each candidate with drag/gravity and stop when target becomes unreachable.

Use the same finite bounds and movement rules, but count each initial velocity pair once if it ever hits. Stop a simulation when its position has passed horizontal reach or dropped below the target while descending. Left-hand and cross-axis targets also work within the below-origin domain.

### Expected outcome
The same target admits 112 different initial velocity pairs, as does its leftward mirror.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 112, 112, 30, 1, 2.
  - Case 1: expected 112; actual 112
  - Case 2: expected 112; actual 112
  - Case 3: expected 30; actual 30
  - Case 4: expected 1; actual 1
  - Case 5: expected 2; actual 2
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 112, 112, 30, 1, 2.
  - Case 1: expected 112; actual 112
  - Case 2: expected 112; actual 112
  - Case 3: expected 30; actual 30
  - Case 4: expected 1; actual 1
  - Case 5: expected 2; actual 2
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 112, 112, 30, 1, 2.
  - Case 1: expected 112; actual 112
  - Case 2: expected 112; actual 112
  - Case 3: expected 30; actual 30
  - Case 4: expected 1; actual 1
  - Case 5: expected 2; actual 2

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
