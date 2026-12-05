# 2020 · Day 10: Adapter Array

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/10

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A pile of power adapters needs to bridge an outlet to the device. A valid chain can only climb a small amount between adjacent ratings, but many adapters may be optional.

## Part 1 — Problem
Multiply counts of 1- and 3-jolt differences.

### Proposed solution / implementation approach
Sort with outlet zero and device max+3.

Sort the ratings and include the outlet at zero and the device at the largest listed rating plus three. Count the gaps of one and three in the full chain, then multiply those two counts.

### Expected outcome
The smaller sample has seven one-jolt gaps and five three-jolt gaps, giving 35.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 35.
  - Case 1: expected 35; actual 35
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 35.
  - Case 1: expected 35; actual 35
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 35.
  - Case 1: expected 35; actual 35

## Part 2 — Problem
Count valid adapter arrangements.

### Proposed solution / implementation approach
DP ways[j]=sum ways[j-1..j-3] for available j.

Count arrangements in ascending order. The number of ways to reach a rating is the sum of ways to reach any available rating one, two, or three below it. Starting with one way to reach the outlet, the device’s total counts every valid chain once.

### Expected outcome
The smaller sample has 8 valid arrangements from outlet to device.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 8.
  - Case 1: expected 8; actual 8
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 8.
  - Case 1: expected 8; actual 8
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 8.
  - Case 1: expected 8; actual 8

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
