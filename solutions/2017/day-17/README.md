# 2017 · Day 17: Spinlock

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/17

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A spinning buffer inserts successive numbers after stepping around its ring. The small version asks about the last inserted number, while the large version only asks what follows zero.

## Part 1 — Problem
Find value after 2017 in circular buffer.

### Proposed solution / implementation approach
Insert each new value at (pos+step)%length+1.

The current position starts at zero. Before inserting i, step around the i existing entries with modular arithmetic. Insert i after the reached slot, then make that new index current. Once all insertions are done, read the next slot, wrapping if necessary.

### Expected outcome
Step size 3 gives 638 after the last insertion at the default 2017 steps.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 638, 0, 56.
  - Case 1: expected 638; actual 638
  - Case 2: expected 0; actual 0; arguments: --insertions 50
  - Case 3: expected 56; actual 56; arguments: --insertions 123
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 638, 0, 56.
  - Case 1: expected 638; actual 638
  - Case 2: expected 0; actual 0; arguments: --insertions 50
  - Case 3: expected 56; actual 56; arguments: --insertions 123
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 638, 0, 56.
  - Case 1: expected 638; actual 638
  - Case 2: expected 0; actual 0; arguments: --insertions 50
  - Case 3: expected 56; actual 56; arguments: --insertions 123

## Part 2 — Problem
Find value after zero after 50 million insertions.

### Proposed solution / implementation approach
Track insertion position and only update result when position is one.

Zero stays at index zero because each insertion occurs after an existing slot and never at index zero. Track only the current index and the last value inserted at index one; every other insertion leaves the answer unchanged.

### Expected outcome
Step size 3 gives 1222153 immediately after zero at the full 50 million insertions.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1222153, 1, 16.
  - Case 1: expected 1222153; actual 1222153
  - Case 2: expected 1; actual 1; arguments: --insertions 50
  - Case 3: expected 16; actual 16; arguments: --insertions 123
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1222153, 1, 16.
  - Case 1: expected 1222153; actual 1222153
  - Case 2: expected 1; actual 1; arguments: --insertions 50
  - Case 3: expected 16; actual 16; arguments: --insertions 123
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 1222153, 1, 16.
  - Case 1: expected 1222153; actual 1222153
  - Case 2: expected 1; actual 1; arguments: --insertions 50
  - Case 3: expected 16; actual 16; arguments: --insertions 123

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
