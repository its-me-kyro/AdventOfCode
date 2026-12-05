# 2020 · Day 22: Crab Combat

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/22

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
You play a two-player card game against a crab. The first rules compare cards directly; the second can decide a round by starting a smaller game.

## Part 1 — Problem
Score winning deck.

### Proposed solution / implementation approach
Simulate queues, winner appends own card then loser's.

Use two ordered queues. Each round removes the first card from each queue, then appends the cards to the winner's deck with the winning card first. When one deck is empty, multiply the surviving cards by positions counted from the bottom and add the products.

### Expected outcome
The fixture beginning with decks 9,2,6,3,1 and 5,8,4,7,10 has a winning score of 306.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 306.
  - Case 1: expected 306; actual 306
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 306.
  - Case 1: expected 306; actual 306
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 306.
  - Case 1: expected 306; actual 306

## Part 2 — Problem
Play recursive combat.

### Proposed solution / implementation approach
Track per-game repeated states, recurse on eligible subdecks, score winner.

Record both decks together before each round, separately for every game. A repeat awards that game to player one. If both decks have enough cards after drawing, recurse on copies of the specified top cards. Otherwise the higher card wins as before. Score the winning deck of the original game.

### Expected outcome
Under the recursive rules, the same decks give a winning score of 291.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 291.
  - Case 1: expected 291; actual 291
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 291.
  - Case 1: expected 291; actual 291
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 291.
  - Case 1: expected 291; actual 291

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
