# 2017 · Day 23: Coprocessor Conflagration

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/23

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
An unfamiliar coprocessor runs a small instruction listing. You inspect what it does first, then solve the larger calculation it encodes under another starting configuration.

## Part 1 — Problem
Count mul instructions executed.

### Proposed solution / implementation approach
Interpret set sub mul jnz and count mul.

Interpret assignment, subtraction, multiplication and conditional jumps with a program counter. Read a literal as its integer value and a register as its stored value, initially zero. Record how many multiply instructions actually execute before the counter exits the program.

### Expected outcome
A short custom branching program executes multiplication twice when register a starts at zero.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 164.
  - Case 1: expected 2; actual 2
  - Case 2: expected 164; actual 164
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 164.
  - Case 1: expected 2; actual 2
  - Case 2: expected 164; actual 164
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 2, 164.
  - Case 1: expected 2; actual 2
  - Case 2: expected 164; actual 164

## Part 2 — Problem
Find h with a=1.

### Proposed solution / implementation approach
Analyze assembly as counting composites in arithmetic progression; verify constants from input.

Start register a at one. Interpret the prelude, then optimize only if every instruction in the canonical arithmetic loop matches and the current positive progression has a reachable endpoint. The inner loops detect a factorization, so the final h increments once per composite in that progression. Unmatched code falls back to the exact interpreter.

### Expected outcome
A verified equivalent kernel for values 5, 7, 9 and 11 adds only one to the starting h of 10. Altering the actual update instruction forces the interpreter and yields 13 instead.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 8, 11, 13, 16.
  - Case 1: expected 8; actual 8
  - Case 2: expected 11; actual 11
  - Case 3: expected 13; actual 13
  - Case 4: expected 16; actual 16
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 8, 11, 13, 16.
  - Case 1: expected 8; actual 8
  - Case 2: expected 11; actual 11
  - Case 3: expected 13; actual 13
  - Case 4: expected 16; actual 16
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 8, 11, 13, 16.
  - Case 1: expected 8; actual 8
  - Case 2: expected 11; actual 11
  - Case 3: expected 13; actual 13
  - Case 4: expected 16; actual 16

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
