# 2022 · Day 02: Rock Paper Scissors

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/2

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
An elf shares a rock-paper-scissors strategy guide. The second symbol turns out to tell you the intended result rather than the shape.

## Original note from uploaded project
Score a rock-paper-scissors guide, first as shapes and then as win/draw/lose instructions.

## Part 1 — Problem
Score moves from strategy guide.

### Proposed solution / implementation approach
Map shapes to 0–2, compute outcome modulo three and add shape score.

Map the symbols to the two chosen shapes. Compare them cyclically and score the selected shape plus the outcome score.

### Expected outcome
The first reproducible fixture gives 15. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-1/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 15.
  - Case 1: expected 15; actual 15
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 15.
  - Case 1: expected 15; actual 15
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 15.
  - Case 1: expected 15; actual 15

## Part 2 — Problem
Second symbol specifies desired outcome.

### Proposed solution / implementation approach
Compute needed shape using opponent plus outcome offset, then score.

Map the second symbol to lose, draw, or win. Choose the shape immediately before, equal to, or immediately after the opponent in the cyclic order, then score it.

### Expected outcome
The first reproducible fixture gives 12. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-2/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 12.
  - Case 1: expected 12; actual 12
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 12.
  - Case 1: expected 12; actual 12
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 12.
  - Case 1: expected 12; actual 12

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
