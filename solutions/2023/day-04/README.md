# 2023 · Day 04: Scratchcards

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/4

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The elves hand you a batch of scratchcards. You score matches on each card, then discover that matches also earn copies of the cards that follow.

## Part 1 — Problem
Sum points from matching numbers.

### Proposed solution / implementation approach
Intersect winning/owned sets; score 2^(matches-1) for positive matches.

Compare the winning and held number sets. A card with no match gets zero; otherwise start at one point and double once for every match after the first.

### Expected outcome
The six-card example has 13 points.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 13, 3, 2.
  - Case 1: expected 13; actual 13
  - Case 2: expected 3; actual 3
  - Case 3: expected 2; actual 2
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 13, 3, 2.
  - Case 1: expected 13; actual 13
  - Case 2: expected 3; actual 3
  - Case 3: expected 2; actual 2
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 13, 3, 2.
  - Case 1: expected 13; actual 13
  - Case 2: expected 3; actual 3
  - Case 3: expected 2; actual 2

## Part 2 — Problem
Count all cards including copies.

### Proposed solution / implementation approach
Propagate each card's multiplicity forward to next match-count cards.

Start with one copy of every card and process in line order. If a card has k matches, add its entire current copy count to each of the next k cards that exists. All contributions go forward, so the count is final when the current card is processed.

### Expected outcome
Those same cards produce 30 total cards after all copies are propagated.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 30, 7, 3.
  - Case 1: expected 30; actual 30
  - Case 2: expected 7; actual 7
  - Case 3: expected 3; actual 3
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 30, 7, 3.
  - Case 1: expected 30; actual 30
  - Case 2: expected 7; actual 7
  - Case 3: expected 3; actual 3
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 30, 7, 3.
  - Case 1: expected 30; actual 30
  - Case 2: expected 7; actual 7
  - Case 3: expected 3; actual 3

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
