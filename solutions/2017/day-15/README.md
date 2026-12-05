# 2017 · Day 15: Dueling Generators

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/15

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Two unusual generators are producing lists of values. A judge compares the matching positions in their sequences, first directly and then after the generators have filtered their own lists.

## Part 1 — Problem
Count matching low 16 bits across 40 million pairs.

### Proposed solution / implementation approach
Iterate modular generators and compare masked values.

Start with the two given seeds. Advance each sequence with its own multiplier and the common modulus. On each of 40 million paired advances, compare only the low 16 bits. The seeds themselves are not judged.

### Expected outcome
The seeds 65 and 8921 give 588 matches across 40 million pairs.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 588, 1, 0.
  - Case 1: expected 588; actual 588
  - Case 2: expected 1; actual 1; arguments: --pairs 5
  - Case 3: expected 0; actual 0; arguments: --pairs 50000
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 588, 1, 0.
  - Case 1: expected 588; actual 588
  - Case 2: expected 1; actual 1; arguments: --pairs 5
  - Case 3: expected 0; actual 0; arguments: --pairs 50000
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 588, 1, 0.
  - Case 1: expected 588; actual 588
  - Case 2: expected 1; actual 1; arguments: --pairs 5
  - Case 3: expected 0; actual 0; arguments: --pairs 50000

## Part 2 — Problem
Use filtered generators and 5 million pairs.

### Proposed solution / implementation approach
Skip A values not divisible by 4 and B not divisible by 8 before comparing.

Advance each sequence until its next accepted value: A must be divisible by four and B by eight. Pair those accepted values in order, even though the generators may take different numbers of advances. Compare the low 16 bits for five million accepted pairs.

### Expected outcome
With filtering, the same seeds give 309 matches across five million accepted pairs.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 309, 0, 4.
  - Case 1: expected 309; actual 309
  - Case 2: expected 0; actual 0; arguments: --pairs 5
  - Case 3: expected 4; actual 4; arguments: --pairs 50000
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 309, 0, 4.
  - Case 1: expected 309; actual 309
  - Case 2: expected 0; actual 0; arguments: --pairs 5
  - Case 3: expected 4; actual 4; arguments: --pairs 50000
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 309, 0, 4.
  - Case 1: expected 309; actual 309
  - Case 2: expected 0; actual 0; arguments: --pairs 5
  - Case 3: expected 4; actual 4; arguments: --pairs 50000

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
