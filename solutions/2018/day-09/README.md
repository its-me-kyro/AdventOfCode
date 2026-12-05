# 2018 · Day 09: Marble Mania

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/9

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The elves hold a marble competition. The game normally inserts a new marble into a circle, but certain turns remove one and score points.

## Part 1 — Problem
Find high score in marble game.

### Proposed solution / implementation approach
Use deque rotations for normal insertion and special multiple-of-23 removal.

Use each marble number as an index into two arrays containing the circle's previous and next links. A normal turn splices a new node between two links. A multiple of 23 walks seven links back, removes that marble, and adds the two marble values to the current player's score.

### Expected outcome
With nine players and a final marble of 25, the high score is 32. The published ten-player, 1,618-marble game scores 8,317.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 32, 8317, 32, 0.
  - Case 1: expected 32; actual 32
  - Case 2: expected 8317; actual 8317
  - Case 3: expected 32; actual 32
  - Case 4: expected 0; actual 0
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 32, 8317, 32, 0.
  - Case 1: expected 32; actual 32
  - Case 2: expected 8317; actual 8317
  - Case 3: expected 32; actual 32
  - Case 4: expected 0; actual 0
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 32, 8317, 32, 0.
  - Case 1: expected 32; actual 32
  - Case 2: expected 8317; actual 8317
  - Case 3: expected 32; actual 32
  - Case 4: expected 0; actual 0

## Part 2 — Problem
Play with 100 times as many marbles.

### Proposed solution / implementation approach
Use same O(n) deque or linked list algorithm.

Run the same circle simulation with one hundred times the given final marble. Insertion and removal still use constant work per turn, with constant seven-step motion on scoring turns and linear storage.

### Expected outcome
Scaling the nine-player game to 2,500 marbles gives 22,563; scaling the ten-player game to 161,800 gives 74,765,078. Both were cross-checked by a separate list simulator.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 22563, 74765078, 77344, 297.
  - Case 1: expected 22563; actual 22563
  - Case 2: expected 74765078; actual 74765078
  - Case 3: expected 77344; actual 77344
  - Case 4: expected 297; actual 297
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 22563, 74765078, 77344, 297.
  - Case 1: expected 22563; actual 22563
  - Case 2: expected 74765078; actual 74765078
  - Case 3: expected 77344; actual 77344
  - Case 4: expected 297; actual 297
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 22563, 74765078, 77344, 297.
  - Case 1: expected 22563; actual 22563
  - Case 2: expected 74765078; actual 74765078
  - Case 3: expected 77344; actual 77344
  - Case 4: expected 297; actual 297

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
