# 2016 · Day 02: Bathroom Security

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/2

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A list of directions gives a bathroom entry code. The real keypad has a different shape from the one first assumed.

## Part 1 — Problem
Decode a keypad code from movement lines.

### Proposed solution / implementation approach
Clamp moves to valid cells on the square keypad; record each line's final key.

Start at 5 and apply moves that stay inside the square keypad. Record the current key at the end of each line.

### Expected outcome
The four-line sample opens the square keypad with 1985.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1985.
  - Case 1: expected 1985; actual 1985
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1985.
  - Case 1: expected 1985; actual 1985
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1985.
  - Case 1: expected 1985; actual 1985

## Part 2 — Problem
Decode on the diamond keypad.

### Proposed solution / implementation approach
Use a coordinate map of valid diamond keys with identical movement logic.

Keep the same walk but treat the missing cells of the diamond keypad as blocked, including any out-of-range positions.

### Expected outcome
The same instructions on the diamond keypad give 5DB3.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5DB3.
  - Case 1: expected 5DB3; actual 5DB3
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5DB3.
  - Case 1: expected 5DB3; actual 5DB3
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 5DB3.
  - Case 1: expected 5DB3; actual 5DB3

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
