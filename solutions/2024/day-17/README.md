# 2024 · Day 17: Chronospatial Computer

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/17

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
An unfamiliar three-register computer at the Historians’ stop prints one short digit stream. The follow-up asks what starting register value makes it reproduce the sequence of its own instructions.

## Part 1 — Problem
Run three-register program and output digits.

### Proposed solution / implementation approach
Implement combo operands, eight opcodes and instruction pointer exactly.

Read instructions as opcode/operand pairs, keeping track of the literal and combo operand modes. A taken jump directly replaces the instruction index, while other operations advance two cells. Store each output digit in order. Division by a power of two is a right shift on nonnegative registers.

### Expected outcome
Register A = 729 with the published short program outputs 4,6,3,5,6,3,5,2,1,0.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 4,6,3,5,6,3,5,2,1,0, 7,2,0, 0,0, 1,1.
  - Case 1: expected 4,6,3,5,6,3,5,2,1,0; actual 4,6,3,5,6,3,5,2,1,0
  - Case 2: expected 7,2,0; actual 7,2,0
  - Case 3: expected 0,0; actual 0,0
  - Case 4: expected 1,1; actual 1,1
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 4,6,3,5,6,3,5,2,1,0, 7,2,0, 0,0, 1,1.
  - Case 1: expected 4,6,3,5,6,3,5,2,1,0; actual 4,6,3,5,6,3,5,2,1,0
  - Case 2: expected 7,2,0; actual 7,2,0
  - Case 3: expected 0,0; actual 0,0
  - Case 4: expected 1,1; actual 1,1
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 4,6,3,5,6,3,5,2,1,0, 7,2,0, 0,0, 1,1.
  - Case 1: expected 4,6,3,5,6,3,5,2,1,0; actual 4,6,3,5,6,3,5,2,1,0
  - Case 2: expected 7,2,0; actual 7,2,0
  - Case 3: expected 0,0; actual 0,0
  - Case 4: expected 1,1; actual 1,1

## Part 2 — Problem
Find smallest A reproducing program output.

### Proposed solution / implementation approach
Analyze loop's base-eight output structure; build A from suffix matches and verify full execution.

For the puzzle loop, first verify a single jump back, one output, and a fixed divide of register A by eight per iteration. Also check that any reads of B and C follow writes in the same loop. An additional low octal digit then adds one loop iteration ahead of the existing output suffix. Grow all surviving octal candidates against progressively longer program suffixes, choose the smallest, and re-execute the whole program to verify it.

### Expected outcome
The sample program 0,3,5,4,3,0 reproduces itself with A = 117440. The original XOR-loop fixture returns 1011511709.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 117440, 1011511709.
  - Case 1: expected 117440; actual 117440
  - Case 2: expected 1011511709; actual 1011511709
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 117440, 1011511709.
  - Case 1: expected 117440; actual 117440
  - Case 2: expected 1011511709; actual 1011511709
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 117440, 1011511709.
  - Case 1: expected 117440; actual 117440
  - Case 2: expected 1011511709; actual 1011511709

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
