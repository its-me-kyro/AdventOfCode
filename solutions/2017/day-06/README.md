# 2017 · Day 06: Memory Reallocation

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/6

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A debugger is examining a memory rebalancer that keeps returning to configurations it has already produced.

## Part 1 — Problem
Count redistributions before a bank configuration repeats.

### Proposed solution / implementation approach
Track tuple states; redistribute max bank to following positions with lowest-index tie break.

Map each full configuration to its first occurrence. Select the lowest-index bank among the largest, empty it, give every bank its quotient share and distribute the remainder starting at the next bank. The first repeated configuration ends the count.

### Expected outcome
Starting from 0, 2, 7, 0 gives a repeat after five cycles.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 5, 5, 1, 1.
  - Case 1: expected 5; actual 5
  - Case 2: expected 5; actual 5
  - Case 3: expected 1; actual 1
  - Case 4: expected 1; actual 1
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 5, 5, 1, 1.
  - Case 1: expected 5; actual 5
  - Case 2: expected 5; actual 5
  - Case 3: expected 1; actual 1
  - Case 4: expected 1; actual 1
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 5, 5, 1, 1.
  - Case 1: expected 5; actual 5
  - Case 2: expected 5; actual 5
  - Case 3: expected 1; actual 1
  - Case 4: expected 1; actual 1

## Part 2 — Problem
Find loop length.

### Proposed solution / implementation approach
Store first step for each state and subtract on repeat.

The repeated state already has its initial step recorded. Subtract that step from the current step to find the cycle length; the transient before the loop is not included.

### Expected outcome
The loop in that configuration sequence is four cycles long.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 4, 5, 1, 1.
  - Case 1: expected 4; actual 4
  - Case 2: expected 5; actual 5
  - Case 3: expected 1; actual 1
  - Case 4: expected 1; actual 1
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 4, 5, 1, 1.
  - Case 1: expected 4; actual 4
  - Case 2: expected 5; actual 5
  - Case 3: expected 1; actual 1
  - Case 4: expected 1; actual 1
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 4, 5, 1, 1.
  - Case 1: expected 4; actual 4
  - Case 2: expected 5; actual 5
  - Case 3: expected 1; actual 1
  - Case 4: expected 1; actual 1

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
