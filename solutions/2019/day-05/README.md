# 2019 · Day 05: Sunny with a Chance of Asteroids

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/5

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A spacecraft maintenance program tests a newly upgraded computer. The program reacts to different diagnostic mode values.

## Part 1 — Problem
Run diagnostic Intcode with input one.

### Proposed solution / implementation approach
Implement parameter modes, input and output in VM.

Supply input 1. Decode opcode and parameter modes independently: position mode reads an address, while immediate mode reads the literal. Preserve writes in the same memory map and return the last diagnostic output.

### Expected outcome
A custom echo program returns 1 when started in diagnostic mode 1.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 1, 0, 1, 1, 42, 26.
  - Case 1: expected 1; actual 1
  - Case 2: expected 0; actual 0
  - Case 3: expected 1; actual 1
  - Case 4: expected 1; actual 1
  - Case 5: expected 42; actual 42
  - Case 6: expected 26; actual 26
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 1, 0, 1, 1, 42, 26.
  - Case 1: expected 1; actual 1
  - Case 2: expected 0; actual 0
  - Case 3: expected 1; actual 1
  - Case 4: expected 1; actual 1
  - Case 5: expected 42; actual 42
  - Case 6: expected 26; actual 26
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 1, 0, 1, 1, 42, 26.
  - Case 1: expected 1; actual 1
  - Case 2: expected 0; actual 0
  - Case 3: expected 1; actual 1
  - Case 4: expected 1; actual 1
  - Case 5: expected 42; actual 42
  - Case 6: expected 26; actual 26

## Part 2 — Problem
Run with input five and new jump/comparison instructions.

### Proposed solution / implementation approach
Implement opcodes 5–8 and report diagnostic output.

Supply input 5. Conditional jumps can replace the instruction pointer; comparisons store zero or one. Run to halt and report the final output.

### Expected outcome
A custom position-mode equality program checks whether the input equals five and returns 1.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 5, 1, 0, 1, 42, 26.
  - Case 1: expected 5; actual 5
  - Case 2: expected 1; actual 1
  - Case 3: expected 0; actual 0
  - Case 4: expected 1; actual 1
  - Case 5: expected 42; actual 42
  - Case 6: expected 26; actual 26
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 5, 1, 0, 1, 42, 26.
  - Case 1: expected 5; actual 5
  - Case 2: expected 1; actual 1
  - Case 3: expected 0; actual 0
  - Case 4: expected 1; actual 1
  - Case 5: expected 42; actual 42
  - Case 6: expected 26; actual 26
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 5, 1, 0, 1, 42, 26.
  - Case 1: expected 5; actual 5
  - Case 2: expected 1; actual 1
  - Case 3: expected 0; actual 0
  - Case 4: expected 1; actual 1
  - Case 5: expected 42; actual 42
  - Case 6: expected 26; actual 26

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
