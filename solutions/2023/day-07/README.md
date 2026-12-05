# 2023 · Day 07: Camel Cards

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/7

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Hands in a camel-themed card game are ranked by their repeated-card patterns and their original card order. Later, jokers can substitute for other cards when choosing a category.

## Part 1 — Problem
Rank hands and sum rank times bid.

### Proposed solution / implementation approach
Classify by sorted multiplicities then compare original card ranks.

Sort multiplicities descending, which orders the categories from weakest to strongest. A tie compares the original five cards left to right, without rearranging them. Multiply each bid by the hand’s one-based rank and sum.

### Expected outcome
The five-hand example gives total winnings of 6440.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 6440, 274, 21624, 20038, 22856.
  - Case 1: expected 6440; actual 6440
  - Case 2: expected 274; actual 274
  - Case 3: expected 21624; actual 21624
  - Case 4: expected 20038; actual 20038
  - Case 5: expected 22856; actual 22856
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 6440, 274, 21624, 20038, 22856.
  - Case 1: expected 6440; actual 6440
  - Case 2: expected 274; actual 274
  - Case 3: expected 21624; actual 21624
  - Case 4: expected 20038; actual 20038
  - Case 5: expected 22856; actual 22856
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 6440, 274, 21624, 20038, 22856.
  - Case 1: expected 6440; actual 6440
  - Case 2: expected 274; actual 274
  - Case 3: expected 21624; actual 21624
  - Case 4: expected 20038; actual 20038
  - Case 5: expected 22856; actual 22856

## Part 2 — Problem
Treat J as joker for category and lowest rank for tie breaks.

### Proposed solution / implementation approach
Add joker count to largest other group (all jokers special) then classify.

Remove jokers while counting and add them all to the largest remaining group; concentrating them yields the strongest category. For a category tie, keep the original printed characters and rank each joker below every other card.

### Expected outcome
Treating J as a joker in those same hands gives 5905.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 5905, 291, 20967, 19554, 24060.
  - Case 1: expected 5905; actual 5905
  - Case 2: expected 291; actual 291
  - Case 3: expected 20967; actual 20967
  - Case 4: expected 19554; actual 19554
  - Case 5: expected 24060; actual 24060
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 5905, 291, 20967, 19554, 24060.
  - Case 1: expected 5905; actual 5905
  - Case 2: expected 291; actual 291
  - Case 3: expected 20967; actual 20967
  - Case 4: expected 19554; actual 19554
  - Case 5: expected 24060; actual 24060
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 5905, 291, 20967, 19554, 24060.
  - Case 1: expected 5905; actual 5905
  - Case 2: expected 291; actual 291
  - Case 3: expected 20967; actual 20967
  - Case 4: expected 19554; actual 19554
  - Case 5: expected 24060; actual 24060

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
