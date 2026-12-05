# 2015 · Day 17: No Such Thing as Too Much

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/17

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The elves need to fit a fixed amount of eggnog into the containers they have. Container sizes can repeat, but each physical container is distinct.

## Part 1 — Problem
Count container subsets totaling 150 liters.

### Proposed solution / implementation approach
Enumerate index subsets or subset-sum DP counting ways.

Track how many ways reach each volume and container count. Each container contributes once, and descending volume iteration prevents using it again during the same update. Sum the counts at the target volume.

### Expected outcome
Test case: 20 / 15 / 10 / 5 / 5 (options: --liters 25) → 4. See the reproducible fixture for the exact input.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 3.
  - Case 1: expected 4; actual 4; arguments: --liters 25
  - Case 2: expected 3; actual 3
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 3.
  - Case 1: expected 4; actual 4; arguments: --liters 25
  - Case 2: expected 3; actual 3
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 3.
  - Case 1: expected 4; actual 4; arguments: --liters 25
  - Case 2: expected 3; actual 3

## Part 2 — Problem
Count solutions using the fewest containers.

### Proposed solution / implementation approach
Track counts by number chosen and return the first nonzero bucket.

Look in the target-volume row from the fewest containers upward. The first nonzero count answers this part; larger selections are not counted.

### Expected outcome
Test case: 20 / 15 / 10 / 5 / 5 (options: --liters 25) → 3. See the reproducible fixture for the exact input.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 1.
  - Case 1: expected 3; actual 3; arguments: --liters 25
  - Case 2: expected 1; actual 1
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 1.
  - Case 1: expected 3; actual 3; arguments: --liters 25
  - Case 2: expected 1; actual 1
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 3, 1.
  - Case 1: expected 3; actual 3; arguments: --liters 25
  - Case 2: expected 1; actual 1

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
