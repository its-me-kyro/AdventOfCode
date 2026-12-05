# 2017 · Day 05: A Maze of Twisty Trampolines, All Alike

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/5

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A program needs to escape a maze whose instructions change every time it jumps. The input lists the starting offsets.

## Part 1 — Problem
Count jumps before exiting offset array.

### Proposed solution / implementation approach
Read offset, increment its cell, then jump by old value.

Begin at index zero. Save the current offset, increase the array cell, then add the saved offset to the index. Count every executed jump, including the one leaving either end.

### Expected outcome
The public offsets 0, 3, 0, 1, −3 take five jumps.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 5, 1, 4.
  - Case 1: expected 5; actual 5
  - Case 2: expected 1; actual 1
  - Case 3: expected 4; actual 4
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 5, 1, 4.
  - Case 1: expected 5; actual 5
  - Case 2: expected 1; actual 1
  - Case 3: expected 4; actual 4
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 5, 1, 4.
  - Case 1: expected 5; actual 5
  - Case 2: expected 1; actual 1
  - Case 3: expected 4; actual 4

## Part 2 — Problem
Decrement offsets at least three instead.

### Proposed solution / implementation approach
Apply conditional update before each jump.

Keep the same execution order, but if the old offset was at least three, decrease its cell instead of increasing it. The move still uses the old value.

### Expected outcome
The same offsets take ten jumps with the conditional update.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 10, 1, 4.
  - Case 1: expected 10; actual 10
  - Case 2: expected 1; actual 1
  - Case 3: expected 4; actual 4
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 10, 1, 4.
  - Case 1: expected 10; actual 10
  - Case 2: expected 1; actual 1
  - Case 3: expected 4; actual 4
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 10, 1, 4.
  - Case 1: expected 10; actual 10
  - Case 2: expected 1; actual 1
  - Case 3: expected 4; actual 4

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
