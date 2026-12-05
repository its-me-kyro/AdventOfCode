# 2015 · Day 22: Wizard Simulator 20XX

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/22

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A wizard fights a boss using spells and timed effects. The harder version also drains health at the start of the wizard’s turns.

## Part 1 — Problem
Find least mana winning a spell battle.

### Proposed solution / implementation approach
Dijkstra over HP, mana, boss HP, effect timers and turn; apply effects and spell legality exactly.

Run Dijkstra over combat states including health, mana, boss health, and timers. Start-of-turn effects apply before a valid spell is chosen. Since spell costs are nonnegative, the least-cost winning state is optimal.

### Expected outcome
Test case: Hit Points: 13 / Damage: 8 (options: 10 250) → 226. See the reproducible fixture for the exact input.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 226, 641, 106.
  - Case 1: expected 226; actual 226; arguments: 10 250
  - Case 2: expected 641; actual 641; arguments: 10 250
  - Case 3: expected 106; actual 106; arguments: 4 500
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 226, 641, 106.
  - Case 1: expected 226; actual 226; arguments: 10 250
  - Case 2: expected 641; actual 641; arguments: 10 250
  - Case 3: expected 106; actual 106; arguments: 4 500
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 226, 641, 106.
  - Case 1: expected 226; actual 226; arguments: 10 250
  - Case 2: expected 641; actual 641; arguments: 10 250
  - Case 3: expected 106; actual 106; arguments: 4 500

## Part 2 — Problem
Hard mode loses one HP at each player turn start.

### Proposed solution / implementation approach
Add penalty before effects and run the same shortest-path search.

Use the same state search with one point of health lost at the start of each player turn, before effects. If that penalty defeats the player, later effects cannot rescue the state.

### Expected outcome
Test case: Hit Points: 8 / Damage: 2 (options: 4 500) → 199. See the reproducible fixture for the exact input.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 199, 53, -1.
  - Case 1: expected 199; actual 199; arguments: 4 500
  - Case 2: expected 53; actual 53; arguments: 2 53
  - Case 3: expected -1; actual -1; arguments: 1 53
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 199, 53, -1.
  - Case 1: expected 199; actual 199; arguments: 4 500
  - Case 2: expected 53; actual 53; arguments: 2 53
  - Case 3: expected -1; actual -1; arguments: 1 53
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 199, 53, -1.
  - Case 1: expected 199; actual 199; arguments: 4 500
  - Case 2: expected 53; actual 53; arguments: 2 53
  - Case 3: expected -1; actual -1; arguments: 1 53

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
