# 2018 · Day 01: Chronal Calibration

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/1

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A calibration device changes frequency by a list of signed values. First find the ending frequency, then watch for the first repeated reading.

## Original note from uploaded project
Apply a list of frequency changes. Report the total, then the first frequency seen twice.

## Part 1 — Problem
Sum frequency changes.

### Proposed solution / implementation approach
Sum signed integers.

Parse each signed integer and sum the changes starting at zero.

### Expected outcome
+1, −2, +3, +1 leave the device at frequency 3.

### Source code
- [Python](part-1/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 3.
  - Case 1: expected 3; actual 3
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 3.
  - Case 1: expected 3; actual 3
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 3.
  - Case 1: expected 3; actual 3

## Part 2 — Problem
Find first repeated cumulative frequency.

### Proposed solution / implementation approach
Cycle changes from zero and maintain a seen set.

Cycle the input as needed. Keep previously observed frequencies, including zero, in a set and return the first one reached again.

### Expected outcome
Repeating that same list first revisits frequency 2.

### Source code
- [Python](part-2/python/solution.py) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — Preserved from uploaded React archive; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2.
  - Case 1: expected 2; actual 2

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
