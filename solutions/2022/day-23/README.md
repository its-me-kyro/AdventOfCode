# 2022 · Day 23: Unstable Diffusion

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/23

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Elves try to spread out across an open grid. Every elf assesses the neighborhood before anyone moves, and the preferred movement directions rotate.

## Part 1 — Problem
Count empty ground after ten rounds of elf moves.

### Proposed solution / implementation approach
Propose moves by rotating direction priorities, cancel contested targets, update simultaneously.

An elf with no adjacent neighbors stays put. Otherwise, check its current priority order and propose the first direction whose three adjacent cells are empty. Apply only proposals with a unique target, and rotate the first-priority direction. After ten rounds, subtract the elf count from the enclosing rectangle area.

### Expected outcome
The larger published grove has 110 empty tiles in the enclosing rectangle after ten rounds.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 110, 0, 1, 2, 25.
  - Case 1: expected 110; actual 110
  - Case 2: expected 0; actual 0
  - Case 3: expected 1; actual 1
  - Case 4: expected 2; actual 2
  - Case 5: expected 25; actual 25
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 110, 0, 1, 2, 25.
  - Case 1: expected 110; actual 110
  - Case 2: expected 0; actual 0
  - Case 3: expected 1; actual 1
  - Case 4: expected 2; actual 2
  - Case 5: expected 25; actual 25
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 110, 0, 1, 2, 25.
  - Case 1: expected 110; actual 110
  - Case 2: expected 0; actual 0
  - Case 3: expected 1; actual 1
  - Case 4: expected 2; actual 2
  - Case 5: expected 25; actual 25

## Part 2 — Problem
Find first round with no movement.

### Proposed solution / implementation approach
Continue same simulation until no elf changes position.

Apply the same round simulation and check successful movement after resolving collisions. Return the one-based index of the first round in which nobody moved, even if some proposed the same target.

### Expected outcome
That grove first has a round without successful movement on round 20.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 20, 1, 1, 4, 4.
  - Case 1: expected 20; actual 20
  - Case 2: expected 1; actual 1
  - Case 3: expected 1; actual 1
  - Case 4: expected 4; actual 4
  - Case 5: expected 4; actual 4
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 20, 1, 1, 4, 4.
  - Case 1: expected 20; actual 20
  - Case 2: expected 1; actual 1
  - Case 3: expected 1; actual 1
  - Case 4: expected 4; actual 4
  - Case 5: expected 4; actual 4
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 20, 1, 1, 4, 4.
  - Case 1: expected 20; actual 20
  - Case 2: expected 1; actual 1
  - Case 3: expected 1; actual 1
  - Case 4: expected 4; actual 4
  - Case 5: expected 4; actual 4

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
