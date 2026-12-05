# 2017 · Day 19: A Series of Tubes

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/19

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A packet follows a path drawn as an ASCII diagram. Letters encountered on the route carry a message, and every occupied step contributes to the travel length.

## Part 1 — Problem
Collect letters along diagram path.

### Proposed solution / implementation approach
Follow straight until plus junction, then choose valid perpendicular path.

Enter at the top row vertical marker and keep the current direction through ordinary path cells, letters, and crossings. Only a plus sign forces a perpendicular turn. Record letters in the order they are visited, preserving whitespace in the input.

### Expected outcome
The public packet diagram spells ABCDEF.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): ABCDEF, ABC.
  - Case 1: expected ABCDEF; actual ABCDEF
  - Case 2: expected ABC; actual ABC
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): ABCDEF, ABC.
  - Case 1: expected ABCDEF; actual ABCDEF
  - Case 2: expected ABC; actual ABC
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): ABCDEF, ABC.
  - Case 1: expected ABCDEF; actual ABCDEF
  - Case 2: expected ABC; actual ABC

## Part 2 — Problem
Count steps along route.

### Proposed solution / implementation approach
Increment step count per traversed non-space cell.

Use the same traversal and count every occupied cell entered, including the entrance and the last tile before leaving the diagram. Do not count the blank cell reached after the route ends.

### Expected outcome
The same diagram takes 38 steps when the entrance and final occupied cell are counted.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 38, 9.
  - Case 1: expected 38; actual 38
  - Case 2: expected 9; actual 9
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 38, 9.
  - Case 1: expected 38; actual 38
  - Case 2: expected 9; actual 9
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 38, 9.
  - Case 1: expected 38; actual 38
  - Case 2: expected 9; actual 9

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
