# 2017 · Day 25: The Halting Problem

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/25

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A small machine reads and writes a binary tape. Its blueprint determines a move and state transition for each possible read value, and you must report the tape checksum at a fixed time.

## Part 1 — Problem
Compute diagnostic checksum of Turing machine.

### Proposed solution / implementation approach
Parse transition table; simulate sparse tape and count ones after specified steps.

Parse the initial control state, step count and both branches for every state. Use a set for tape positions holding one, because all other positions are zero. Each step reads the current cell, looks up its branch, changes the cell, shifts the head and adopts the next control state. Count remaining ones after the final step.

### Expected outcome
An original 20-step blueprint that always writes one and moves right leaves 20 ones. Tests also cover movement left, state switches, erasing and zero steps.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 20, 37, 0.
  - Case 1: expected 20; actual 20
  - Case 2: expected 37; actual 37
  - Case 3: expected 0; actual 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 20, 37, 0.
  - Case 1: expected 20; actual 20
  - Case 2: expected 37; actual 37
  - Case 3: expected 0; actual 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 20, 37, 0.
  - Case 1: expected 20; actual 20
  - Case 2: expected 37; actual 37
  - Case 3: expected 0; actual 0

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
