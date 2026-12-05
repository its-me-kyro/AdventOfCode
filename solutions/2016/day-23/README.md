# 2016 · Day 23: Safe Cracking

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/23

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A recovered keypad program mutates its own instructions. The same small interpreter must model those changes before it can determine the result for each starting setting.

## Part 1 — Problem
Evaluate self-modifying assembunny with a=7.

### Proposed solution / implementation approach
Implement tgl and invalid-instruction skipping along with base interpreter.

Keep a mutable copy of the instruction list and start register a at 7. A toggle changes the target opcode according to its number of operands while keeping those operands. Skip invalid writes created by toggles, then return register a when the instruction pointer leaves the program.

### Expected outcome
The official toggle example finishes with register a equal to 3.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 3, 8, 7, 19, 10, -5, 28.
  - Case 1: expected 3; actual 3
  - Case 2: expected 8; actual 8
  - Case 3: expected 7; actual 7
  - Case 4: expected 19; actual 19
  - Case 5: expected 10; actual 10
  - Case 6: expected -5; actual -5
  - Case 7: expected 28; actual 28
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 3, 8, 7, 19, 10, -5, 28.
  - Case 1: expected 3; actual 3
  - Case 2: expected 8; actual 8
  - Case 3: expected 7; actual 7
  - Case 4: expected 19; actual 19
  - Case 5: expected 10; actual 10
  - Case 6: expected -5; actual -5
  - Case 7: expected 28; actual 28
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 3, 8, 7, 19, 10, -5, 28.
  - Case 1: expected 3; actual 3
  - Case 2: expected 8; actual 8
  - Case 3: expected 7; actual 7
  - Case 4: expected 19; actual 19
  - Case 5: expected 10; actual 10
  - Case 6: expected -5; actual -5
  - Case 7: expected 28; actual 28

## Part 2 — Problem
Use a=12.

### Proposed solution / implementation approach
Optimize recognized addition/multiplication loops while preserving toggled semantics.

Start register a at 12. To avoid repeated arithmetic work, detect the exact addition and multiplication loops in the current, potentially toggled program. Replace a loop with its closed form only when its decreasing counters are positive and all source and destination registers obey the required non-aliasing checks.

### Expected outcome
In an independent program that multiplies 3 by 4 and adds it to register a, starting at 12 gives 24. When a prior toggle changes that loop to subtraction, the same fixture family yields 0 instead.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 3, 13, 12, 24, 15, 0, 48.
  - Case 1: expected 3; actual 3
  - Case 2: expected 13; actual 13
  - Case 3: expected 12; actual 12
  - Case 4: expected 24; actual 24
  - Case 5: expected 15; actual 15
  - Case 6: expected 0; actual 0
  - Case 7: expected 48; actual 48
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 3, 13, 12, 24, 15, 0, 48.
  - Case 1: expected 3; actual 3
  - Case 2: expected 13; actual 13
  - Case 3: expected 12; actual 12
  - Case 4: expected 24; actual 24
  - Case 5: expected 15; actual 15
  - Case 6: expected 0; actual 0
  - Case 7: expected 48; actual 48
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 3, 13, 12, 24, 15, 0, 48.
  - Case 1: expected 3; actual 3
  - Case 2: expected 13; actual 13
  - Case 3: expected 12; actual 12
  - Case 4: expected 24; actual 24
  - Case 5: expected 15; actual 15
  - Case 6: expected 0; actual 0
  - Case 7: expected 48; actual 48

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
