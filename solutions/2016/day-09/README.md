# 2016 · Day 09: Explosives in Cyberspace

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/9

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A file you encounter in the facility uses a compact repetition notation. The expanded text could be huge, so work out its length without constructing it.

## Part 1 — Problem
Find decompressed length without recursion.

### Proposed solution / implementation approach
Parse marker lengths and repetition counts; add A*B and skip consumed bytes.

Remove whitespace, then scan the compressed characters. A literal contributes one. A marker gives a length and a multiplier, so add their product and jump over the stated span without interpreting anything inside it.

### Expected outcome
X(8x2)(3x3)ABCY expands to 18 characters when inner markers are treated as literal text.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 6, 7, 18, 1000000000000000000000002.
  - Case 1: expected 6; actual 6
  - Case 2: expected 7; actual 7
  - Case 3: expected 18; actual 18
  - Case 4: expected 1000000000000000000000002; actual 1000000000000000000000002
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 6, 7, 18, 1000000000000000000000002.
  - Case 1: expected 6; actual 6
  - Case 2: expected 7; actual 7
  - Case 3: expected 18; actual 18
  - Case 4: expected 1000000000000000000000002; actual 1000000000000000000000002
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 6, 7, 18, 1000000000000000000000002.
  - Case 1: expected 6; actual 6
  - Case 2: expected 7; actual 7
  - Case 3: expected 18; actual 18
  - Case 4: expected 1000000000000000000000002; actual 1000000000000000000000002

## Part 2 — Problem
Allow nested markers.

### Proposed solution / implementation approach
Recursively evaluate marker spans or accumulate weights without expanding strings.

A marker now opens a bounded subrange whose contents may contain additional markers. Keep a stack of range ends, repetition factors, and counted lengths. At a range end, multiply its counted length by its factor and add it to its parent. Exact large integers retain the result even when it exceeds ordinary machine-word sizes.

### Expected outcome
The same input expands to 20 characters when inner markers are interpreted recursively.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 20, 241920, 445, 1000000000000000000000002, 2000000000000000000000000000000000000000000000000, 2.
  - Case 1: expected 20; actual 20
  - Case 2: expected 241920; actual 241920
  - Case 3: expected 445; actual 445
  - Case 4: expected 1000000000000000000000002; actual 1000000000000000000000002
  - Case 5: expected 2000000000000000000000000000000000000000000000000; actual 2000000000000000000000000000000000000000000000000
  - Case 6: expected 2; actual 2
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 20, 241920, 445, 1000000000000000000000002, 2000000000000000000000000000000000000000000000000, 2.
  - Case 1: expected 20; actual 20
  - Case 2: expected 241920; actual 241920
  - Case 3: expected 445; actual 445
  - Case 4: expected 1000000000000000000000002; actual 1000000000000000000000002
  - Case 5: expected 2000000000000000000000000000000000000000000000000; actual 2000000000000000000000000000000000000000000000000
  - Case 6: expected 2; actual 2
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 20, 241920, 445, 1000000000000000000000002, 2000000000000000000000000000000000000000000000000, 2.
  - Case 1: expected 20; actual 20
  - Case 2: expected 241920; actual 241920
  - Case 3: expected 445; actual 445
  - Case 4: expected 1000000000000000000000002; actual 1000000000000000000000002
  - Case 5: expected 2000000000000000000000000000000000000000000000000; actual 2000000000000000000000000000000000000000000000000
  - Case 6: expected 2; actual 2

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
