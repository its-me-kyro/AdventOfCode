# 2016 · Day 15: Timing is Everything

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2016/day/15

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A rotating sculpture drops a capsule through a series of discs. Choose a release time when every slot clears the capsule on arrival.

## Part 1 — Problem
Find earliest capsule release satisfying disc alignments.

### Proposed solution / implementation approach
Solve t+i+start congruent to zero modulo each disc size using incremental CRT.

Write one remainder condition per disc: the starting slot plus the arrival time must be zero modulo the disc size. Starting with time zero and period one, merge discs in turn. Compatible times repeat at the least common multiple of processed sizes, so each merge preserves every earlier condition while retaining the least nonnegative answer.

### Expected outcome
The two-disc official example first allows a release at time 5.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 5, 14, 3.
  - Case 1: expected 5; actual 5
  - Case 2: expected 14; actual 14
  - Case 3: expected 3; actual 3
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 5, 14, 3.
  - Case 1: expected 5; actual 5
  - Case 2: expected 14; actual 14
  - Case 3: expected 3; actual 3
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 5, 14, 3.
  - Case 1: expected 5; actual 5
  - Case 2: expected 14; actual 14
  - Case 3: expected 3; actual 3

## Part 2 — Problem
Add another disc.

### Proposed solution / implementation approach
Append its congruence and solve again.

Append one disc with eleven slots and initial position zero, then do the same remainder merge. Its arrival delay is the next disc number; treating it as simultaneous with the previous disc would produce a different constraint.

### Expected outcome
Adding the eleven-slot disc to that example first allows release at time 85.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 85, 206, 63.
  - Case 1: expected 85; actual 85
  - Case 2: expected 206; actual 206
  - Case 3: expected 63; actual 63
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 85, 206, 63.
  - Case 1: expected 85; actual 85
  - Case 2: expected 206; actual 206
  - Case 3: expected 63; actual 63
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 85, 206, 63.
  - Case 1: expected 85; actual 85
  - Case 2: expected 206; actual 206
  - Case 3: expected 63; actual 63

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
