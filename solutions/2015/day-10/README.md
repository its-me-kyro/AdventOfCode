# 2015 · Day 10: Elves Look, Elves Say

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/10

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A holiday workshop game turns each row of digits into a description of the row before it. The only thing you need to report is how long the game’s sequence gets.

## Part 1 — Problem
Find sequence length after 40 look-and-say rounds.

### Proposed solution / implementation approach
Run-length encode each maximal group as count followed by digit.

Read the input as text so that individual digits and any leading zeros are preserved. For each step, scan from left to right. At the start of a run, advance until the digit changes and append the run length followed by its digit to a fresh output sequence. That run must be consecutive: identical digits separated by another digit are counted independently. Use the newly built sequence as the input to the next step. After 40 steps, return the length rather than converting the sequence to a number.

### Expected outcome
With seed 1, the default 40 rounds produce a length of 82,350. The independently checked five-round result has length 6.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 6, 3, 82350.
  - Case 1: expected 6; actual 6; arguments: --rounds 5
  - Case 2: expected 3; actual 3; arguments: --rounds 1
  - Case 3: expected 82350; actual 82350
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 6, 3, 82350.
  - Case 1: expected 6; actual 6; arguments: --rounds 5
  - Case 2: expected 3; actual 3; arguments: --rounds 1
  - Case 3: expected 82350; actual 82350
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 6, 3, 82350.
  - Case 1: expected 6; actual 6; arguments: --rounds 5
  - Case 2: expected 3; actual 3; arguments: --rounds 1
  - Case 3: expected 82350; actual 82350

## Part 2 — Problem
Find length after 50 rounds.

### Proposed solution / implementation approach
Continue the iterative transformation for ten more rounds.

Use the same transformation for 50 steps. Equivalently, you can take the sequence produced at step 40 and run ten more passes; its length alone is not enough to resume. Build output in chunks or append to a string buffer rather than repeatedly copying the entire output. Each pass requires time proportional to its input plus output length and storage proportional to the two strings being processed.

### Expected outcome
With the same seed, the default 50 rounds produce a length of 1,166,642. The fixture also checks that a run of twelve 1s becomes a length-3 sequence in a single round.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 6, 3, 1166642.
  - Case 1: expected 6; actual 6; arguments: --rounds 5
  - Case 2: expected 3; actual 3; arguments: --rounds 1
  - Case 3: expected 1166642; actual 1166642
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 6, 3, 1166642.
  - Case 1: expected 6; actual 6; arguments: --rounds 5
  - Case 2: expected 3; actual 3; arguments: --rounds 1
  - Case 3: expected 1166642; actual 1166642
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 6, 3, 1166642.
  - Case 1: expected 6; actual 6; arguments: --rounds 5
  - Case 2: expected 3; actual 3; arguments: --rounds 1
  - Case 3: expected 1166642; actual 1166642

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
