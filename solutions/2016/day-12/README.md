# 2016 · Day 12: Leonardo's Monorail

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/12

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A nearby monorail has a boot routine written for the newly assembled computer. Running the small program reveals the value needed to continue.

## Part 1 — Problem
Run assembunny and return register a.

### Proposed solution / implementation approach
Interpret cpy inc dec jnz with register/immediate operands.

Use four registers and an instruction pointer. Resolve each operand by reading its register or parsing a signed integer. Copy and arithmetic instructions advance to the next line; a nonzero conditional jump uses the offset relative to its current instruction. Halt when the pointer leaves the program and print register a.

### Expected outcome
The official six-instruction program finishes with register a equal to 42.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 42, 1, 9007199254740993.
  - Case 1: expected 42; actual 42
  - Case 2: expected 1; actual 1
  - Case 3: expected 9007199254740993; actual 9007199254740993
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 42, 1, 9007199254740993.
  - Case 1: expected 42; actual 42
  - Case 2: expected 1; actual 1
  - Case 3: expected 9007199254740993; actual 9007199254740993
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 42, 1, 9007199254740993.
  - Case 1: expected 42; actual 42
  - Case 2: expected 1; actual 1
  - Case 3: expected 9007199254740993; actual 9007199254740993

## Part 2 — Problem
Initialize c to one.

### Proposed solution / implementation approach
Run same interpreter with changed register state.

Initialize c to one rather than zero, and take the instructions from the same input. This changes which jumps are taken or which values are copied without changing the execution model. Read register a after the interpreter halts.

### Expected outcome
In an independent loop-and-branch fixture, initializing c to one leads to a = 3 instead of the Part 1 result a = 1.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 42, 3, 9007199254740993.
  - Case 1: expected 42; actual 42
  - Case 2: expected 3; actual 3
  - Case 3: expected 9007199254740993; actual 9007199254740993
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 42, 3, 9007199254740993.
  - Case 1: expected 42; actual 42
  - Case 2: expected 3; actual 3
  - Case 3: expected 9007199254740993; actual 9007199254740993
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 42, 3, 9007199254740993.
  - Case 1: expected 42; actual 42
  - Case 2: expected 3; actual 3
  - Case 3: expected 9007199254740993; actual 9007199254740993

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
