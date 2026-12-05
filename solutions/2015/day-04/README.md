# 2015 · Day 04: The Ideal Stocking Stuffer

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/4

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Santa needs a challenge value whose digest starts with a particular pattern. The input selects the challenge key, and the search tests numbers in order.

## Part 1 — Problem
Find the first integer whose MD5 digest with the secret starts with five zero hex digits.

### Proposed solution / implementation approach
Enumerate nonnegative integers in order and hash secret plus decimal index.

Append each candidate’s decimal digits to the key and hash the resulting bytes. Five leading zero hex digits are equivalent to checking two zero bytes and the high half of the third byte. The first matching candidate is minimal because the scan is ascending.

### Expected outcome
Test case: abcdef → 609043. See the reproducible fixture for the exact input.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 609043, 1048970.
  - Case 1: expected 609043; actual 609043
  - Case 2: expected 1048970; actual 1048970
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 609043, 1048970.
  - Case 1: expected 609043; actual 609043
  - Case 2: expected 1048970; actual 1048970
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 609043, 1048970.
  - Case 1: expected 609043; actual 609043
  - Case 2: expected 1048970; actual 1048970

## Part 2 — Problem
Require six leading zero hex digits.

### Proposed solution / implementation approach
Repeat the same search with the stricter prefix.

Require all three leading bytes to be zero. The same ascending scan proves the first success is the minimum; the stronger condition generally takes about sixteen times more trials.

### Expected outcome
Test case: abcdef → 6742839. See the reproducible fixture for the exact input.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 6742839, 5714438.
  - Case 1: expected 6742839; actual 6742839
  - Case 2: expected 5714438; actual 5714438
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 6742839, 5714438.
  - Case 1: expected 6742839; actual 6742839
  - Case 2: expected 5714438; actual 5714438
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 6742839, 5714438.
  - Case 1: expected 6742839; actual 6742839
  - Case 2: expected 5714438; actual 5714438

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
