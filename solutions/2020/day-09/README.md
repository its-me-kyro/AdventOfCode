# 2020 · Day 09: Encoding Error

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/9

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The next encoding system checks each reading against a rolling preamble. Once one reading fails, a consecutive span of earlier readings helps reveal why.

## Part 1 — Problem
Find first value not sum of two distinct previous 25 entries.

### Proposed solution / implementation approach
Maintain window and test two-sum with multiplicities.

For each reading after the preamble, test whether its value equals the sum of two entries from the immediately preceding window. A complement lookup against values already scanned in that window ensures two distinct positions. Return the first reading without a valid pair.

### Expected outcome
With the sample option --preamble 5, the first number not formed from two preceding values is 127. The normal default remains 25.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 127.
  - Case 1: expected 127; actual 127; arguments: --preamble 5
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 127.
  - Case 1: expected 127; actual 127; arguments: --preamble 5
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 127.
  - Case 1: expected 127; actual 127; arguments: --preamble 5

## Part 2 — Problem
Find contiguous range totaling invalid value.

### Proposed solution / implementation approach
Use sliding window for positive values and return min+max of range.

Find a run of at least two consecutive values whose sum equals the first invalid reading. One way is to look for two running prefix sums that differ by the target. When a matching span is found, add its smallest and largest values.

### Expected outcome
With --preamble 5, the matching span is 15, 25, 47, 40; 15 + 47 = 62.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 62.
  - Case 1: expected 62; actual 62; arguments: --preamble 5
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 62.
  - Case 1: expected 62; actual 62; arguments: --preamble 5
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 62.
  - Case 1: expected 62; actual 62; arguments: --preamble 5

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
