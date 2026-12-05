# 2018 · Day 19: Go With The Flow

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/19

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A program for a six-register device changes its control flow through a register that is tied to the instruction pointer. One starting configuration makes the program spend a long time in a nested loop.

## Part 1 — Problem
Run six-register machine with bound instruction pointer.

### Proposed solution / implementation approach
Implement 16 operations and pointer binding semantics.

Before each operation, write the current pointer to its bound register. Execute the operation, read the new pointer back, and increment it. Continue until the pointer leaves the program and return register zero.

### Expected outcome
The public bound-pointer example returns 6. A custom recognized divisor loop with target 36 sums its divisors to 91.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 6, 7, 91, 81, 27, 24902280, 24902280.
  - Case 1: expected 6; actual 6
  - Case 2: expected 7; actual 7
  - Case 3: expected 91; actual 91
  - Case 4: expected 81; actual 81
  - Case 5: expected 27; actual 27
  - Case 6: expected 24902280; actual 24902280
  - Case 7: expected 24902280; actual 24902280
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 6, 7, 91, 81, 27, 24902280, 24902280.
  - Case 1: expected 6; actual 6
  - Case 2: expected 7; actual 7
  - Case 3: expected 91; actual 91
  - Case 4: expected 81; actual 81
  - Case 5: expected 27; actual 27
  - Case 6: expected 24902280; actual 24902280
  - Case 7: expected 24902280; actual 24902280
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 6, 7, 91, 81, 27, 24902280, 24902280.
  - Case 1: expected 6; actual 6
  - Case 2: expected 7; actual 7
  - Case 3: expected 91; actual 91
  - Case 4: expected 81; actual 81
  - Case 5: expected 27; actual 27
  - Case 6: expected 24902280; actual 24902280
  - Case 7: expected 24902280; actual 24902280

## Part 2 — Problem
Run with register zero initialized to one.

### Proposed solution / implementation approach
Recognize divisor-summing loop, verify target initialization and sum divisors in O(sqrt n).

Start register zero at one. Interpret ordinary instructions unchanged, but recognize a precisely matched nested loop that adds each divisor of a fixed target. Sum divisor pairs up to the integer square root and restore all affected registers to their loop-exit state. A near-match or another program takes the ordinary interpreter path.

### Expected outcome
The same custom loop returns 92 because register zero starts at 1. Changing the accumulation operation forces the interpreter and returns 82.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 16, 92, 82, 28, 24902281, 24902281.
  - Case 1: expected 16; actual 16
  - Case 2: expected 92; actual 92
  - Case 3: expected 82; actual 82
  - Case 4: expected 28; actual 28
  - Case 5: expected 24902281; actual 24902281
  - Case 6: expected 24902281; actual 24902281
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 16, 92, 82, 28, 24902281, 24902281.
  - Case 1: expected 16; actual 16
  - Case 2: expected 92; actual 92
  - Case 3: expected 82; actual 82
  - Case 4: expected 28; actual 28
  - Case 5: expected 24902281; actual 24902281
  - Case 6: expected 24902281; actual 24902281
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 16, 92, 82, 28, 24902281, 24902281.
  - Case 1: expected 16; actual 16
  - Case 2: expected 92; actual 92
  - Case 3: expected 82; actual 82
  - Case 4: expected 28; actual 28
  - Case 5: expected 24902281; actual 24902281
  - Case 6: expected 24902281; actual 24902281

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
