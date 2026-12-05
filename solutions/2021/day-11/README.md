# 2021 · Day 11: Dumbo Octopus

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/11

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A cavern of light-sensitive octopuses forces the crew to predict flashes before continuing underwater.

## Part 1 — Problem
Count flashes in 100 steps.

### Proposed solution / implementation approach
Increment all, queue cells above nine, propagate once per cell then reset flashed cells.

Increment every energy level, then queue any cell crossing the flash threshold. Each flash updates its eight possible neighbors; queue a neighbor only as it first crosses the threshold, so no cell flashes twice in one step. Reset all flashes after the cascade. Sum flashes for 100 steps.

### Expected outcome
The published 10-by-10 example flashes 1656 times across the first 100 steps.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1656, 10, 22, 40.
  - Case 1: expected 1656; actual 1656
  - Case 2: expected 10; actual 10
  - Case 3: expected 22; actual 22
  - Case 4: expected 40; actual 40
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1656, 10, 22, 40.
  - Case 1: expected 1656; actual 1656
  - Case 2: expected 10; actual 10
  - Case 3: expected 22; actual 22
  - Case 4: expected 40; actual 40
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 1656, 10, 22, 40.
  - Case 1: expected 1656; actual 1656
  - Case 2: expected 10; actual 10
  - Case 3: expected 22; actual 22
  - Case 4: expected 40; actual 40

## Part 2 — Problem
Find first synchronized flash.

### Proposed solution / implementation approach
Continue until flash count equals grid size.

Run the same deterministic transitions and stop on the first step where the flash count equals the number of cells. If an arbitrary test map returns to a prior state without synchronizing, it never will, so the program reports −1.

### Expected outcome
The same example first synchronizes at step 195.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 195, 1, -1, 1.
  - Case 1: expected 195; actual 195
  - Case 2: expected 1; actual 1
  - Case 3: expected -1; actual -1
  - Case 4: expected 1; actual 1
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 195, 1, -1, 1.
  - Case 1: expected 195; actual 195
  - Case 2: expected 1; actual 1
  - Case 3: expected -1; actual -1
  - Case 4: expected 1; actual 1
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 195, 1, -1, 1.
  - Case 1: expected 195; actual 195
  - Case 2: expected 1; actual 1
  - Case 3: expected -1; actual -1
  - Case 4: expected 1; actual 1

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
