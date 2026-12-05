# 2021 · Day 21: Dirac Dice

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/21

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The submarine computer proposes a board game during the descent. The first die is predictable; the second one splits the game into universes.

## Part 1 — Problem
Find losing score times rolls of deterministic game.

### Proposed solution / implementation approach
Simulate cyclic die and board positions until score reaches 1000.

Maintain both pawn positions, both scores, and the running count of die rolls. Each turn rolls three times, moving around the cyclic board before adding the landing space to the score. Stop when the current player reaches 1000 and multiply the opposing score by the roll count.

### Expected outcome
Starting spaces 4 and 8 give a losing score times roll count of 739785.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 739785, 598416, 920079, 925605, 571032.
  - Case 1: expected 739785; actual 739785
  - Case 2: expected 598416; actual 598416
  - Case 3: expected 920079; actual 920079
  - Case 4: expected 925605; actual 925605
  - Case 5: expected 571032; actual 571032
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 739785, 598416, 920079, 925605, 571032.
  - Case 1: expected 739785; actual 739785
  - Case 2: expected 598416; actual 598416
  - Case 3: expected 920079; actual 920079
  - Case 4: expected 925605; actual 925605
  - Case 5: expected 571032; actual 571032
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 739785, 598416, 920079, 925605, 571032.
  - Case 1: expected 739785; actual 739785
  - Case 2: expected 598416; actual 598416
  - Case 3: expected 920079; actual 920079
  - Case 4: expected 925605; actual 925605
  - Case 5: expected 571032; actual 571032

## Part 2 — Problem
Find maximum universe wins with quantum dice.

### Proposed solution / implementation approach
Memoized recursion on positions/scores/turn, weight sums of three dice by multiplicity.

The twenty-seven three-roll outcomes collapse to seven possible sums with different multiplicities. Memoize the two win counts for each pair of positions and scores, treating the next player as current and swapping the returned counts back. Multiply each successor by the number of ways to roll its sum, and return the larger win total.

### Expected outcome
The same starting spaces give a maximum of 444356092776315 universe wins.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 444356092776315, 32491093007709, 56852759190649, 486638407378784, 49975322685009.
  - Case 1: expected 444356092776315; actual 444356092776315
  - Case 2: expected 32491093007709; actual 32491093007709
  - Case 3: expected 56852759190649; actual 56852759190649
  - Case 4: expected 486638407378784; actual 486638407378784
  - Case 5: expected 49975322685009; actual 49975322685009
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 444356092776315, 32491093007709, 56852759190649, 486638407378784, 49975322685009.
  - Case 1: expected 444356092776315; actual 444356092776315
  - Case 2: expected 32491093007709; actual 32491093007709
  - Case 3: expected 56852759190649; actual 56852759190649
  - Case 4: expected 486638407378784; actual 486638407378784
  - Case 5: expected 49975322685009; actual 49975322685009
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 444356092776315, 32491093007709, 56852759190649, 486638407378784, 49975322685009.
  - Case 1: expected 444356092776315; actual 444356092776315
  - Case 2: expected 32491093007709; actual 32491093007709
  - Case 3: expected 56852759190649; actual 56852759190649
  - Case 4: expected 486638407378784; actual 486638407378784
  - Case 5: expected 49975322685009; actual 49975322685009

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
