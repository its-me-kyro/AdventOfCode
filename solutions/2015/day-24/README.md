# 2015 · Day 24: It Hangs in the Balance

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/24

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Santa is splitting packages into equal-weight groups. He wants the fewest packages in the first group, and the smallest product among equally small choices.

## Part 1 — Problem
Find smallest first group and then least product in a three-way equal partition.

### Proposed solution / implementation approach
Enumerate target-sum subsets in increasing size/product and verify remaining groups recursively.

Enumerate first-group candidates by increasing item count, then compare products. An eligible first group must hit the target and leave items that can actually be partitioned into the other groups.

### Expected outcome
Test case: 1 / 2 / 3 / 4 / 5 / 7 / 8 / 9 / 10 / 11 → 99. See the reproducible fixture for the exact input.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 99, 3, 2100.
  - Case 1: expected 99; actual 99
  - Case 2: expected 3; actual 3
  - Case 3: expected 2100; actual 2100
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 99, 3, 2100.
  - Case 1: expected 99; actual 99
  - Case 2: expected 3; actual 3
  - Case 3: expected 2100; actual 2100
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 99, 3, 2100.
  - Case 1: expected 99; actual 99
  - Case 2: expected 3; actual 3
  - Case 3: expected 2100; actual 2100

## Part 2 — Problem
Partition into four groups.

### Proposed solution / implementation approach
Use total/4 and the same feasibility check.

Divide the total by four instead of three and require three feasible groups after the first. Keep the same ordering by item count and product.

### Expected outcome
Test case: 1 / 2 / 3 / 4 / 5 / 7 / 8 / 9 / 10 / 11 → 44. See the reproducible fixture for the exact input.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 44, 4, 168.
  - Case 1: expected 44; actual 44
  - Case 2: expected 4; actual 4
  - Case 3: expected 168; actual 168
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 44, 4, 168.
  - Case 1: expected 44; actual 44
  - Case 2: expected 4; actual 4
  - Case 3: expected 168; actual 168
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 44, 4, 168.
  - Case 1: expected 44; actual 44
  - Case 2: expected 4; actual 4
  - Case 3: expected 168; actual 168

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
