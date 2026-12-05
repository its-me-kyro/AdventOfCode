# 2022 · Day 05: Supply Stacks

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/5

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A supply crew moves crates between labeled stacks. Read the initial drawing and the move list, then report the labels on top of the stacks.

## Part 1 — Problem
Find top crates after individual moves.

### Proposed solution / implementation approach
Parse stack drawing, pop/push each crate individually.

Read numeric stack labels from left to right and locate bracketed crates by the label columns. Fill each stack from bottom to top. Removing a block and appending it in reversed order reproduces moving one crate at a time.

### Expected outcome
The three-stack example yields CMZ when crates move separately.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): CMZ, BA.
  - Case 1: expected CMZ; actual CMZ
  - Case 2: expected BA; actual BA
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): CMZ, BA.
  - Case 1: expected CMZ; actual CMZ
  - Case 2: expected BA; actual BA
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): CMZ, BA.
  - Case 1: expected CMZ; actual CMZ
  - Case 2: expected BA; actual BA

## Part 2 — Problem
Move groups without reversing order.

### Proposed solution / implementation approach
Slice top block and extend destination with original order.

Use the same stack representation but append the removed block in its original order. Follow the drawing’s column order rather than sorting numeric IDs when reading the top crates. Empty stacks contribute no letter in custom cases.

### Expected outcome
The same drawing and moves yield MCD when each group keeps its order.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): MCD, AB.
  - Case 1: expected MCD; actual MCD
  - Case 2: expected AB; actual AB
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): MCD, AB.
  - Case 1: expected MCD; actual MCD
  - Case 2: expected AB; actual AB
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): MCD, AB.
  - Case 1: expected MCD; actual MCD
  - Case 2: expected AB; actual AB

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
