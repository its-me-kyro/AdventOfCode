# 2024 · Day 22: Monkey Market

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2024/day/22

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
You trade fruit with buyers whose next offer is generated from a private starting number. Their price changes reveal which shared sales instruction is most valuable.

## Part 1 — Problem
Sum 2000th secret numbers.

### Proposed solution / implementation approach
Apply XOR/multiply/divide stages modulo 2^24 repeatedly.

Generate the next secret with the three specified xor-and-shift operations, discarding all but the low twenty-four bits after each mix. Advance each buyer’s seed two thousand times independently and sum the final secrets.

### Expected outcome
Public seeds 1, 10, 100, and 2024 sum to 37327623 after two thousand rounds.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 37327623, 28881348, 23917750, 22468938, 3.
  - Case 1: expected 37327623; actual 37327623
  - Case 2: expected 28881348; actual 28881348; arguments: --rounds 70
  - Case 3: expected 23917750; actual 23917750; arguments: --rounds 40
  - Case 4: expected 22468938; actual 22468938; arguments: --rounds 3
  - Case 5: expected 3; actual 3; arguments: --rounds 0
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 37327623, 28881348, 23917750, 22468938, 3.
  - Case 1: expected 37327623; actual 37327623
  - Case 2: expected 28881348; actual 28881348; arguments: --rounds 70
  - Case 3: expected 23917750; actual 23917750; arguments: --rounds 40
  - Case 4: expected 22468938; actual 22468938; arguments: --rounds 3
  - Case 5: expected 3; actual 3; arguments: --rounds 0
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 37327623, 28881348, 23917750, 22468938, 3.
  - Case 1: expected 37327623; actual 37327623
  - Case 2: expected 28881348; actual 28881348; arguments: --rounds 70
  - Case 3: expected 23917750; actual 23917750; arguments: --rounds 40
  - Case 4: expected 22468938; actual 22468938; arguments: --rounds 3
  - Case 5: expected 3; actual 3; arguments: --rounds 0

## Part 2 — Problem
Find four-change sequence maximizing bananas.

### Proposed solution / implementation approach
Track price differences, add each buyer's first occurrence sale price per four-tuple, maximize totals.

Track each buyer’s final decimal digit after every step, starting at the original seed’s price. Slide a four-change window; the first occurrence of each window for each buyer contributes that buyer’s current price. Sum contributions across buyers for each window and take the largest sum.

### Expected outcome
Public seeds 1, 2, 3, and 2024 yield a best combined price of 23.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 23, 18, 9, 0, 0.
  - Case 1: expected 23; actual 23
  - Case 2: expected 18; actual 18; arguments: --rounds 70
  - Case 3: expected 9; actual 9; arguments: --rounds 40
  - Case 4: expected 0; actual 0; arguments: --rounds 3
  - Case 5: expected 0; actual 0; arguments: --rounds 0
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 23, 18, 9, 0, 0.
  - Case 1: expected 23; actual 23
  - Case 2: expected 18; actual 18; arguments: --rounds 70
  - Case 3: expected 9; actual 9; arguments: --rounds 40
  - Case 4: expected 0; actual 0; arguments: --rounds 3
  - Case 5: expected 0; actual 0; arguments: --rounds 0
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 23, 18, 9, 0, 0.
  - Case 1: expected 23; actual 23
  - Case 2: expected 18; actual 18; arguments: --rounds 70
  - Case 3: expected 9; actual 9; arguments: --rounds 40
  - Case 4: expected 0; actual 0; arguments: --rounds 3
  - Case 5: expected 0; actual 0; arguments: --rounds 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
