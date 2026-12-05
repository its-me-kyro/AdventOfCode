# 2016 · Day 25: Clock Signal

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/25

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
An antenna needs a timing signal. A short assembly program can produce it, but only if the starting register value gives the required never-ending pattern.

## Part 1 — Problem
Find smallest a that outputs alternating zero and one indefinitely.

### Proposed solution / implementation approach
Interpret assembunny including out; reject wrong output and detect repeated machine state with alternating phase.

Try positive initial values in ascending order. Reject a candidate immediately when it halts or emits an unexpected bit. Record the instruction pointer, all registers, next required bit, and any opcode changes. If the exact state repeats, determinism proves what happens forever: a cycle containing output accepts the candidate, while a silent cycle rejects it.

### Expected outcome
A synthetic program makes candidate 1 emit 128 alternating bits and halt, but sends candidate 2 into a productive alternating cycle. The answer is 2, not 1.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 1, 2, 2, 2, 1, 1.
  - Case 1: expected 1; actual 1
  - Case 2: expected 2; actual 2
  - Case 3: expected 2; actual 2
  - Case 4: expected 2; actual 2
  - Case 5: expected 1; actual 1
  - Case 6: expected 1; actual 1
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 1, 2, 2, 2, 1, 1.
  - Case 1: expected 1; actual 1
  - Case 2: expected 2; actual 2
  - Case 3: expected 2; actual 2
  - Case 4: expected 2; actual 2
  - Case 5: expected 1; actual 1
  - Case 6: expected 1; actual 1
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 1, 2, 2, 2, 1, 1.
  - Case 1: expected 1; actual 1
  - Case 2: expected 2; actual 2
  - Case 3: expected 2; actual 2
  - Case 4: expected 2; actual 2
  - Case 5: expected 1; actual 1
  - Case 6: expected 1; actual 1

## Part 2 — Problem
Complete event star requirement.

### Proposed solution / implementation approach
No second computational task.

### Expected outcome
Official event completion, not a numeric computation.

### Source code
Not applicable.

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
