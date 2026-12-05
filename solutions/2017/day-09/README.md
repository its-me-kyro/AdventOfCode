# 2017 · Day 09: Stream Processing

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/9

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A stream carries nested groups mixed with garbage. Cancellation can hide characters that would otherwise end or change the current structure.

## Part 1 — Problem
Calculate nested group score.

### Proposed solution / implementation approach
Scan characters with garbage and cancellation state, add depth at group opens.

Scan left to right. Outside garbage, opening a group increments depth and adds it to the score. Inside garbage, discard the character after each cancellation marker and ignore group syntax until an uncancelled closing marker.

### Expected outcome
Four groups inside an outer group, each containing ab garbage, produce score 9.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 9, 3, 9, 6.
  - Case 1: expected 9; actual 9
  - Case 2: expected 3; actual 3
  - Case 3: expected 9; actual 9
  - Case 4: expected 6; actual 6
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 9, 3, 9, 6.
  - Case 1: expected 9; actual 9
  - Case 2: expected 3; actual 3
  - Case 3: expected 9; actual 9
  - Case 4: expected 6; actual 6
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 9, 3, 9, 6.
  - Case 1: expected 9; actual 9
  - Case 2: expected 3; actual 3
  - Case 3: expected 9; actual 9
  - Case 4: expected 6; actual 6

## Part 2 — Problem
Count uncanceled garbage characters.

### Proposed solution / implementation approach
Increment count only inside garbage excluding terminators and canceled characters.

With the same state machine, count a character only when it lies inside garbage and is neither a cancellation marker, a canceled character nor the closing marker.

### Expected outcome
The same stream contains eight uncanceled garbage characters.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 8, 17, 0, 6.
  - Case 1: expected 8; actual 8
  - Case 2: expected 17; actual 17
  - Case 3: expected 0; actual 0
  - Case 4: expected 6; actual 6
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 8, 17, 0, 6.
  - Case 1: expected 8; actual 8
  - Case 2: expected 17; actual 17
  - Case 3: expected 0; actual 0
  - Case 4: expected 6; actual 6
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 8, 17, 0, 6.
  - Case 1: expected 8; actual 8
  - Case 2: expected 17; actual 17
  - Case 3: expected 0; actual 0
  - Case 4: expected 6; actual 6

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
