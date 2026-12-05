# 2020 · Day 03: Toboggan Trajectory

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/3

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The first leg down the hillside is by toboggan. The map shows one horizontal strip of a forest that repeats indefinitely to the right.

## Part 1 — Problem
Count trees on slope right 3 down 1.

### Proposed solution / implementation approach
Walk rows with column modulo width.

Start at the top-left and count only locations reached after moving. Each step advances three columns and one row. Reduce the column index modulo the row width to read from the repeated map without expanding it.

### Expected outcome
The sample hillside has 7 trees on the right-three, down-one route.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 7.
  - Case 1: expected 7; actual 7
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 7.
  - Case 1: expected 7; actual 7
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 7.
  - Case 1: expected 7; actual 7

## Part 2 — Problem
Multiply tree counts for five slopes.

### Proposed solution / implementation approach
Parameterize traversal and multiply results.

Use the same slope function for right/down pairs (1,1), (3,1), (5,1), (7,1), and (1,2). Multiply their tree counts. For a down-two slope, only rows actually landed on are inspected.

### Expected outcome
The same map gives route counts 2, 7, 3, 4, and 2; their product is 336.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 336.
  - Case 1: expected 336; actual 336
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 336.
  - Case 1: expected 336; actual 336
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 336.
  - Case 1: expected 336; actual 336

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
