# 2025 · Day 04: Printing Department

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2025/day/4

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Forklifts in the printing department are busy moving paper rolls. Find the accessible rolls so the elves can clear a path toward the cafeteria.

## Part 1 — Problem
Count paper rolls accessible with fewer than four adjacent rolls.

### Proposed solution / implementation approach
Use grid and eight-neighbor counts at each roll.

Check each paper-roll cell against its eight adjacent cells, including diagonals. Count it if fewer than four other rolls surround it.

### Expected outcome
A custom 3 × 3 square filled with rolls: 4. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 4.
  - Case 1: expected 4; actual 4
  - Case 2: expected 4; actual 4
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 4.
  - Case 1: expected 4; actual 4
  - Case 2: expected 4; actual 4
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 4.
  - Case 1: expected 4; actual 4
  - Case 2: expected 4; actual 4

## Part 2 — Problem
Repeatedly remove accessible rolls and count total removed.

### Proposed solution / implementation approach
Queue eligible rolls, delete one at a time and decrement neighboring counts, enqueue newly eligible rolls.

Queue the rolls that can already be lifted. When removing one, decrement the roll counts of its neighbors and queue any newly exposed rolls. Continue until the queue empties.

### Expected outcome
A custom 3 × 3 square filled with rolls: 9. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 9, 4.
  - Case 1: expected 9; actual 9
  - Case 2: expected 4; actual 4
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 9, 4.
  - Case 1: expected 9; actual 9
  - Case 2: expected 4; actual 4
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 9, 4.
  - Case 1: expected 9; actual 9
  - Case 2: expected 4; actual 4

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
