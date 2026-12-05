# 2018 · Day 21: Chronal Conversion

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/21

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A time-travel device executes a six-register program. The controllable starting value must match what the program eventually compares against register zero.

## Part 1 — Problem
Find initial r0 causing earliest halt.

### Proposed solution / implementation approach
Observe value compared with r0 at halt-check instruction.

Interpret the actual program. The first value offered at its final equality probe is the earliest possible halting choice.

### Expected outcome
In an independent modulo-four VM fixture, the first probe value is 1.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1, 0, 3086419.
  - Case 1: expected 1; actual 1
  - Case 2: expected 0; actual 0
  - Case 3: expected 3086419; actual 3086419
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1, 0, 3086419.
  - Case 1: expected 1; actual 1
  - Case 2: expected 0; actual 0
  - Case 3: expected 3086419; actual 3086419
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1, 0, 3086419.
  - Case 1: expected 1; actual 1
  - Case 2: expected 0; actual 0
  - Case 3: expected 3086419; actual 3086419

## Part 2 — Problem
Find initial r0 giving longest run before halt.

### Proposed solution / implementation approach
Collect comparison values until repeat; return last unique, optimizing verified loops.

Force the probe’s unequal branch while tracking every comparison value’s first occurrence and the full machine state at the probe. When the full state repeats, the most recently introduced value is the one that halts latest. A fully matched floor-division loop can be replaced by its mathematically equivalent state transition.

### Expected outcome
A custom VM presents 0 twice before later introducing 1 and 2. The latest first occurrence is 2, even though an earlier output repeated.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 0, 2, 3086419.
  - Case 1: expected 0; actual 0
  - Case 2: expected 2; actual 2
  - Case 3: expected 3086419; actual 3086419
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 0, 2, 3086419.
  - Case 1: expected 0; actual 0
  - Case 2: expected 2; actual 2
  - Case 3: expected 3086419; actual 3086419
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 0, 2, 3086419.
  - Case 1: expected 0; actual 0
  - Case 2: expected 2; actual 2
  - Case 3: expected 3086419; actual 3086419

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
