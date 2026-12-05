# 2021 · Day 14: Extended Polymerization

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/14

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The submarine needs a strong polymer. The crew has a starting chain and instructions for inserting material between neighboring elements.

## Part 1 — Problem
Find element frequency spread after ten steps.

### Proposed solution / implementation approach
Count adjacent pairs and expand each pair into two; count inserted elements.

Represent the chain by overlapping pair counts and a separate histogram of elements. For a rule AB → C, every occurrence of AB contributes once each to AC, CB, and the new element C. Copy unmatched pairs unchanged. After 10 rounds, subtract the least common present element count from the most common.

### Expected outcome
The published NNCB example has a frequency spread of 1588 after 10 rounds.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 1588, 1024, 0, 1, 17406976.
  - Case 1: expected 1588; actual 1588
  - Case 2: expected 1024; actual 1024
  - Case 3: expected 0; actual 0
  - Case 4: expected 1; actual 1
  - Case 5: expected 17406976; actual 17406976
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 1588, 1024, 0, 1, 17406976.
  - Case 1: expected 1588; actual 1588
  - Case 2: expected 1024; actual 1024
  - Case 3: expected 0; actual 0
  - Case 4: expected 1; actual 1
  - Case 5: expected 17406976; actual 17406976
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 1588, 1024, 0, 1, 17406976.
  - Case 1: expected 1588; actual 1588
  - Case 2: expected 1024; actual 1024
  - Case 3: expected 0; actual 0
  - Case 4: expected 1; actual 1
  - Case 5: expected 17406976; actual 17406976

## Part 2 — Problem
Run forty steps.

### Proposed solution / implementation approach
Use same pair-count model with large integers.

Use that same simultaneous pair update for 40 rounds. Counts can grow far beyond any practical expanded chain, so preserve exact integer frequencies and do not materialize the full polymer.

### Expected outcome
The same starting chain has a spread of 2188189693529 after 40 rounds.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 2188189693529, 1099511627776, 0, 1, 18690598160564224.
  - Case 1: expected 2188189693529; actual 2188189693529
  - Case 2: expected 1099511627776; actual 1099511627776
  - Case 3: expected 0; actual 0
  - Case 4: expected 1; actual 1
  - Case 5: expected 18690598160564224; actual 18690598160564224
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 2188189693529, 1099511627776, 0, 1, 18690598160564224.
  - Case 1: expected 2188189693529; actual 2188189693529
  - Case 2: expected 1099511627776; actual 1099511627776
  - Case 3: expected 0; actual 0
  - Case 4: expected 1; actual 1
  - Case 5: expected 18690598160564224; actual 18690598160564224
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 2188189693529, 1099511627776, 0, 1, 18690598160564224.
  - Case 1: expected 2188189693529; actual 2188189693529
  - Case 2: expected 1099511627776; actual 1099511627776
  - Case 3: expected 0; actual 0
  - Case 4: expected 1; actual 1
  - Case 5: expected 18690598160564224; actual 18690598160564224

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
