# 2015 · Day 15: Science for Hungry People

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/15

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The elves are mixing a cookie from ingredients with several attributes. They want the best possible flavor score and add a nutrition requirement later.

## Part 1 — Problem
Optimize cookie score using 100 teaspoons.

### Proposed solution / implementation approach
Enumerate integer compositions of 100; clamp four property totals to zero then multiply.

Generate each allocation of the fixed teaspoon budget, assigning the remainder to the final ingredient. Compute the four weighted properties, clamp negative totals to zero, and keep the highest product.

### Expected outcome
Test case: Official Day 15 example → 62842880. See the reproducible fixture for the exact input.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 62842880, 200000000.
  - Case 1: expected 62842880; actual 62842880
  - Case 2: expected 200000000; actual 200000000
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 62842880, 200000000.
  - Case 1: expected 62842880; actual 62842880
  - Case 2: expected 200000000; actual 200000000
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 62842880, 200000000.
  - Case 1: expected 62842880; actual 62842880
  - Case 2: expected 200000000; actual 200000000

## Part 2 — Problem
Require exactly 500 calories.

### Proposed solution / implementation approach
Filter allocations by calorie total before scoring.

Use the same allocation search but skip candidates unless the weighted calorie total matches the target. This changes which recipes are eligible, not the score formula.

### Expected outcome
Test case: Day 15 example ingredients; 40/60 is the only 500-calorie mix → 57600000. See the reproducible fixture for the exact input.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 57600000, 200000000.
  - Case 1: expected 57600000; actual 57600000
  - Case 2: expected 200000000; actual 200000000
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 57600000, 200000000.
  - Case 1: expected 57600000; actual 57600000
  - Case 2: expected 200000000; actual 200000000
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 57600000, 200000000.
  - Case 1: expected 57600000; actual 57600000
  - Case 2: expected 200000000; actual 200000000

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
