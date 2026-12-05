# 2015 · Day 23: Opening the Turing Lock

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/23

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Two registers and a small instruction list control a computer. Find the final second register value for two starting configurations.

## Part 1 — Problem
Run a two-register assembly program starting at zero.

### Proposed solution / implementation approach
Interpret hlf tpl inc jmp jie jio with a program counter and return b.

Interpret instructions with a program counter and two registers. Conditional jumps select their offset by reading the specified register; ordinary instructions advance one step. Return the second register when the counter leaves the program.

### Expected outcome
Test case: jio a, +2 / inc b / inc b → 2. See the reproducible fixture for the exact input.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 2, 3, 348898422018240358142341014, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 3; actual 3
  - Case 3: expected 348898422018240358142341014; actual 348898422018240358142341014
  - Case 4: expected 2; actual 2
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 2, 3, 348898422018240358142341014, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 3; actual 3
  - Case 3: expected 348898422018240358142341014; actual 348898422018240358142341014
  - Case 4: expected 2; actual 2
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 2, 3, 348898422018240358142341014, 2.
  - Case 1: expected 2; actual 2
  - Case 2: expected 3; actual 3
  - Case 3: expected 348898422018240358142341014; actual 348898422018240358142341014
  - Case 4: expected 2; actual 2

## Part 2 — Problem
Start a at one.

### Proposed solution / implementation approach
Repeat the interpreter with changed initial state.

Run the same interpreter but start the first register at one. The machine rules and returned register stay unchanged.

### Expected outcome
Test case: jio a, +2 / inc b / inc b → 1. See the reproducible fixture for the exact input.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, 3, 348898422018240358142341014, 2.
  - Case 1: expected 1; actual 1
  - Case 2: expected 3; actual 3
  - Case 3: expected 348898422018240358142341014; actual 348898422018240358142341014
  - Case 4: expected 2; actual 2
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, 3, 348898422018240358142341014, 2.
  - Case 1: expected 1; actual 1
  - Case 2: expected 3; actual 3
  - Case 3: expected 348898422018240358142341014; actual 348898422018240358142341014
  - Case 4: expected 2; actual 2
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1, 3, 348898422018240358142341014, 2.
  - Case 1: expected 1; actual 1
  - Case 2: expected 3; actual 3
  - Case 3: expected 348898422018240358142341014; actual 348898422018240358142341014
  - Case 4: expected 2; actual 2

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
