# 2015 · Day 18: Like a GIF For Your Yard

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/18

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A decorative grid of lights follows local neighbor rules. The elves then discover that the corner lights cannot be switched off.

## Part 1 — Problem
Simulate lights for 100 steps.

### Proposed solution / implementation approach
Apply eight-neighbor cellular automaton rules synchronously.

Use separate current and next boards. Each cell’s next state depends on the count of its eight live neighbors in the old board, so copying updates in place would be incorrect.

### Expected outcome
Test case: .#.#.# / ...##. / #....# / ..#... / #.#..# / ####.. (options: --steps 4) → 4. See the reproducible fixture for the exact input.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 0.
  - Case 1: expected 4; actual 4; arguments: --steps 4
  - Case 2: expected 0; actual 0
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 0.
  - Case 1: expected 4; actual 4; arguments: --steps 4
  - Case 2: expected 0; actual 0
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 0.
  - Case 1: expected 4; actual 4; arguments: --steps 4
  - Case 2: expected 0; actual 0

## Part 2 — Problem
Keep four corners always lit.

### Proposed solution / implementation approach
Force corners on initially and after each update.

Switch the four corners on before the first generation and after every update. The other cells still use the same synchronous neighbor rules.

### Expected outcome
Test case: .#.#.# / ...##. / #....# / ..#... / #.#..# / ####.. (options: --steps 5) → 17. See the reproducible fixture for the exact input.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 17, 4.
  - Case 1: expected 17; actual 17; arguments: --steps 5
  - Case 2: expected 4; actual 4
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 17, 4.
  - Case 1: expected 17; actual 17; arguments: --steps 5
  - Case 2: expected 4; actual 4
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 17, 4.
  - Case 1: expected 17; actual 17; arguments: --steps 5
  - Case 2: expected 4; actual 4

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
