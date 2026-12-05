# 2018 · Day 13: Mine Cart Madness

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/13

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The elves transport supplies on a shared railway. Their carts follow fixed track rules, but no one has worked out how to prevent the collisions.

## Part 1 — Problem
Find first cart collision.

### Proposed solution / implementation approach
Simulate reading-order turns, track occupied positions and curve/intersection direction.

Separate the track tiles from the moving carts. Sort carts by row and column at the start of each tick; move them one at a time and consult an occupancy map immediately. Curves change the direction, and intersections cycle through left, straight, and right.

### Expected outcome
The public first-crash layout collides at 7,3.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 7,3, 1,0.
  - Case 1: expected 7,3; actual 7,3
  - Case 2: expected 1,0; actual 1,0
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 7,3, 1,0.
  - Case 1: expected 7,3; actual 7,3
  - Case 2: expected 1,0; actual 1,0
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 7,3, 1,0.
  - Case 1: expected 7,3; actual 7,3
  - Case 2: expected 1,0; actual 1,0

## Part 2 — Problem
Find last cart.

### Proposed solution / implementation approach
Remove both carts immediately on each collision and continue.

Remove both carts immediately when they collide. Their former positions are open to later carts in the same tick, and a removed cart must not take its scheduled turn. Finish each tick until exactly one cart remains.

### Expected outcome
The public elimination layout leaves a cart at 6,4.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 6,4, 3,0, none, 0,0.
  - Case 1: expected 6,4; actual 6,4
  - Case 2: expected 3,0; actual 3,0
  - Case 3: expected none; actual none
  - Case 4: expected 0,0; actual 0,0
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 6,4, 3,0, none, 0,0.
  - Case 1: expected 6,4; actual 6,4
  - Case 2: expected 3,0; actual 3,0
  - Case 3: expected none; actual none
  - Case 4: expected 0,0; actual 0,0
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 6,4, 3,0, none, 0,0.
  - Case 1: expected 6,4; actual 6,4
  - Case 2: expected 3,0; actual 3,0
  - Case 3: expected none; actual none
  - Case 4: expected 0,0; actual 0,0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
