# 2025 · Day 01: Secret Entrance

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2025/day/1

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The elves have planned their work but have no spare time for decorating. On arrival, the entrance is locked, so you must decode a circular safe dial to recover the password.

## Part 1 — Problem
Count times circular dial stops at zero.

### Proposed solution / implementation approach
Start at 50, apply signed rotations modulo 100 and count zero endpoints.

Carry a position from 0 through 99. Apply each signed move modulo 100 and only count a zero at the end of an instruction.

### Expected outcome
The ten-turn example, with the dial starting at 50: 3. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 4.
  - Case 1: expected 3; actual 3
  - Case 2: expected 4; actual 4
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 4.
  - Case 1: expected 3; actual 3
  - Case 2: expected 4; actual 4
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 4.
  - Case 1: expected 3; actual 3
  - Case 2: expected 4; actual 4

## Part 2 — Problem
Count every zero crossing including intermediate clicks.

### Proposed solution / implementation approach
For right moves count multiples of 100 in (position,position+distance]; for left count multiples in [position-distance,position), then update modulo.

Count the multiples of 100 crossed by the unwrapped motion, excluding the starting point and including the landing point. This counts full revolutions without stepping through each click.

### Expected outcome
The ten-turn example, with the dial starting at 50: 6. The exact fixture and arguments are in the test runner.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 6, 5.
  - Case 1: expected 6; actual 6
  - Case 2: expected 5; actual 5
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 6, 5.
  - Case 1: expected 6; actual 6
  - Case 2: expected 5; actual 5
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 6, 5.
  - Case 1: expected 6; actual 6
  - Case 2: expected 5; actual 5

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
