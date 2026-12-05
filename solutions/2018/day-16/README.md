# 2018 · Day 16: Chronal Classification

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/16

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A four-register computer has lost the legend for its numeric instructions. Recorded snapshots provide clues, and the recovered legend makes it possible to run the remaining program.

## Part 1 — Problem
Count samples consistent with at least three opcodes.

### Proposed solution / implementation approach
Evaluate each of 16 operation semantics on samples.

Evaluate all 16 candidate operations on separate copies of each before-state. Count how many candidates reproduce the after-state, then count the samples with at least three matching semantics.

### Expected outcome
The public before/after sample matches three candidate instructions and counts once.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1, 34.
  - Case 1: expected 1; actual 1
  - Case 2: expected 34; actual 34
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1, 34.
  - Case 1: expected 1; actual 1
  - Case 2: expected 34; actual 34
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1, 34.
  - Case 1: expected 1; actual 1
  - Case 2: expected 34; actual 34

## Part 2 — Problem
Deduce opcode mapping and run program.

### Proposed solution / implementation approach
Intersect candidate sets then solve one-to-one assignment and interpret.

Intersect the candidate operation sets for each numeric opcode across all its samples. Solve the resulting one-to-one mapping by branching on the smallest remaining set, and reject inconsistent or ambiguous assignments. Run the program from four zero registers and return register zero.

### Expected outcome
The independently generated nonidentity mapping decodes a test program that sets register zero to 6 and multiplies it by 7, producing 42.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 42, 43.
  - Case 1: expected 42; actual 42
  - Case 2: expected 43; actual 43
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 42, 43.
  - Case 1: expected 42; actual 42
  - Case 2: expected 43; actual 43
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 42, 43.
  - Case 1: expected 42; actual 42
  - Case 2: expected 43; actual 43

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
