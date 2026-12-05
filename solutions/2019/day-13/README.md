# 2019 · Day 13: Care Package

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/13

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
An old Intcode-powered arcade cabinet is among the supplies. Its output describes a screen full of tiles, and later the machine accepts a joystick so the crew can play.

## Part 1 — Problem
Count block tiles from arcade VM.

### Proposed solution / implementation approach
Interpret output triples and count tile ID 2 in final board.

Consume outputs in triples (x, y, tile). Maintain the most recent tile for each coordinate because an update can erase or replace an earlier block. Treat (-1, 0, value) as a score message, not a board tile. Count blocks remaining when the program halts.

### Expected outcome
A synthetic program places two blocks, erases one, and reports score 2. The final block count is 1.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1, 2.
  - Case 1: expected 1; actual 1
  - Case 2: expected 2; actual 2
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1, 2.
  - Case 1: expected 1; actual 1
  - Case 2: expected 2; actual 2
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1, 2.
  - Case 1: expected 1; actual 1
  - Case 2: expected 2; actual 2

## Part 2 — Problem
Win game automatically.

### Proposed solution / implementation approach
Set memory zero to two; feed sign(ballX-paddleX) when input requested and track score.

Set address zero to 2 for free play. Record the most recent horizontal positions of the ball and paddle. When the machine asks for input, return -1, 0, or 1 according to whether the paddle must move left, stay in place, or move right to follow the ball. Update the score from the special triples and output the last score at halt.

### Expected outcome
A synthetic cabinet moves the ball from the left side of the paddle to the right and encodes both joystick commands in its final score of -9.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, -1, 0, -9.
  - Case 1: expected 1; actual 1
  - Case 2: expected -1; actual -1
  - Case 3: expected 0; actual 0
  - Case 4: expected -9; actual -9
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, -1, 0, -9.
  - Case 1: expected 1; actual 1
  - Case 2: expected -1; actual -1
  - Case 3: expected 0; actual 0
  - Case 4: expected -9; actual -9
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, -1, 0, -9.
  - Case 1: expected 1; actual 1
  - Case 2: expected -1; actual -1
  - Case 3: expected 0; actual 0
  - Case 4: expected -9; actual -9

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
