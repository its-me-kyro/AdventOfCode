# 2020 · Day 08: Handheld Halting

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/8

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A handheld game console is stuck during startup. Tracing its tiny instruction set exposes the loop and helps identify the one bad operation.

## Part 1 — Problem
Find accumulator before instruction repeats.

### Proposed solution / implementation approach
Interpret acc/jmp/nop and track visited PCs.

Simulate acc, jmp, and nop with an instruction pointer and accumulator. Add each address to a visited set before executing it. When the next address has already been seen, return the current accumulator without executing the repeated step.

### Expected outcome
The nine-instruction sample revisits an instruction with accumulator 5.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5.
  - Case 1: expected 5; actual 5
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5.
  - Case 1: expected 5; actual 5
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5.
  - Case 1: expected 5; actual 5

## Part 2 — Problem
Repair one jmp/nop to terminate.

### Proposed solution / implementation approach
Try each swap or use reverse reachability to exit; simulate repaired program.

Try exchanging one jmp and nop at a time, leaving acc unchanged. Rerun from the initial state while tracking repeats. Accept the candidate only if execution reaches the address immediately after the last instruction.

### Expected outcome
Changing the jump at zero-based index 7 to nop allows the sample program to terminate with accumulator 8.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 8.
  - Case 1: expected 8; actual 8
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 8.
  - Case 1: expected 8; actual 8
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 8.
  - Case 1: expected 8; actual 8

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
