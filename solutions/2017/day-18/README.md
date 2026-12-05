# 2017 · Day 18: Duet

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/18

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A small assembly program first behaves as a sound player. On a second reading, two copies of the program exchange values and may wait on each other.

## Part 1 — Problem
Recover last sound when rcv condition succeeds.

### Proposed solution / implementation approach
Interpret arithmetic and conditional jumps.

Use zero-initialized registers and a program counter. Track the most recent sent value, evaluate register operands or integer literals, and perform a jump only if its first operand is positive. A receive whose operand is nonzero returns the recorded sound.

### Expected outcome
The public sound-recovery program recovers the sound 4.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 4, -1, 0.
  - Case 1: expected 4; actual 4
  - Case 2: expected -1; actual -1
  - Case 3: expected 0; actual 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 4, -1, 0.
  - Case 1: expected 4; actual 4
  - Case 2: expected -1; actual -1
  - Case 3: expected 0; actual 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 4, -1, 0.
  - Case 1: expected 4; actual 4
  - Case 2: expected -1; actual -1
  - Case 3: expected 0; actual 0

## Part 2 — Problem
Count sends by program 1 in two communicating programs.

### Proposed solution / implementation approach
Run two register machines with queues until both blocked or terminated.

Give each copy its own registers, instruction pointer, FIFO input queue, and program ID in p. A send transfers a value to its peer and a receive waits if the local queue is empty. Execute both copies fairly; when neither can advance during a full round, report the number of sends from program 1.

### Expected outcome
In the public two-program example, program 1 sends three values before the two copies are unable to advance.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 3, 3, 0.
  - Case 1: expected 3; actual 3
  - Case 2: expected 3; actual 3
  - Case 3: expected 0; actual 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 3, 3, 0.
  - Case 1: expected 3; actual 3
  - Case 2: expected 3; actual 3
  - Case 3: expected 0; actual 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 3, 3, 0.
  - Case 1: expected 3; actual 3
  - Case 2: expected 3; actual 3
  - Case 3: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
