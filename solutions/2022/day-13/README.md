# 2022 · Day 13: Distress Signal

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/13

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Nested packets sent by a distress transmitter need to be compared and placed in a consistent order. Two inserted packets then identify a decoder key.

## Part 1 — Problem
Sum indices of correctly ordered packet pairs.

### Proposed solution / implementation approach
Recursive comparator for ints/lists, promoting int to singleton when needed.

Compare integers numerically. For lists, compare elements recursively and return the first disagreement; if the shared prefix is equal, the shorter list sorts first. Promote an integer to a singleton list only when the other side is a list. Sum indices for strictly ordered pairs.

### Expected outcome
The published packet pairs produce an index sum of 13.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 13, 0, 1, 0.
  - Case 1: expected 13; actual 13
  - Case 2: expected 0; actual 0
  - Case 3: expected 1; actual 1
  - Case 4: expected 0; actual 0
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 13, 0, 1, 0.
  - Case 1: expected 13; actual 13
  - Case 2: expected 0; actual 0
  - Case 3: expected 1; actual 1
  - Case 4: expected 0; actual 0
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 13, 0, 1, 0.
  - Case 1: expected 13; actual 13
  - Case 2: expected 0; actual 0
  - Case 3: expected 1; actual 1
  - Case 4: expected 0; actual 0

## Part 2 — Problem
Find product of divider packet indices after sorting.

### Proposed solution / implementation approach
Sort all packets with same comparator and locate inserted dividers by identity.

Append the two divider packets as independently marked objects. Use the same comparator with a stable sort, then multiply the one-based positions of the actual dividers, not positions of equal-looking input packets.

### Expected outcome
The same example produces a decoder key of 140. A custom input with equivalent divider packets verifies that object identity is preserved.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 140, 18, 12, 12.
  - Case 1: expected 140; actual 140
  - Case 2: expected 18; actual 18
  - Case 3: expected 12; actual 12
  - Case 4: expected 12; actual 12
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 140, 18, 12, 12.
  - Case 1: expected 140; actual 140
  - Case 2: expected 18; actual 18
  - Case 3: expected 12; actual 12
  - Case 4: expected 12; actual 12
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 140, 18, 12, 12.
  - Case 1: expected 140; actual 140
  - Case 2: expected 18; actual 18
  - Case 3: expected 12; actual 12
  - Case 4: expected 12; actual 12

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
