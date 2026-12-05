# 2015 · Day 21: RPG Simulator 20XX

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/21

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A turn-based RPG shop lets you choose gear before a boss fight. Find which purchases win cheaply and which expensive purchases still lose.

## Part 1 — Problem
Find cheapest equipment set defeating boss.

### Proposed solution / implementation approach
Enumerate legal gear and compare turns to kill using max(1, attack-defense).

Enumerate one weapon, optional armor, and up to two distinct rings. Damage per turn is at least one. Compare turns to defeat the boss with turns for the boss to defeat the player; the player wins ties by going first.

### Expected outcome
Test case: Hit Points: 87 / Damage: 10 / Armor: 6 → 203. See the reproducible fixture for the exact input.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 203, 239, 202.
  - Case 1: expected 203; actual 203
  - Case 2: expected 239; actual 239
  - Case 3: expected 202; actual 202
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 203, 239, 202.
  - Case 1: expected 203; actual 203
  - Case 2: expected 239; actual 239
  - Case 3: expected 202; actual 202
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 203, 239, 202.
  - Case 1: expected 203; actual 203
  - Case 2: expected 239; actual 239
  - Case 3: expected 202; actual 202

## Part 2 — Problem
Find most expensive losing set.

### Proposed solution / implementation approach
Filter the same combinations for losses and maximize cost.

Use the same loadout and combat model. Filter for losses and keep their maximum rather than the minimum winning cost.

### Expected outcome
Test case: Hit Points: 87 / Damage: 10 / Armor: 6 → 290. See the reproducible fixture for the exact input.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 290, 292, 290.
  - Case 1: expected 290; actual 290
  - Case 2: expected 292; actual 292
  - Case 3: expected 290; actual 290
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 290, 292, 290.
  - Case 1: expected 290; actual 290
  - Case 2: expected 292; actual 292
  - Case 3: expected 290; actual 290
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 290, 292, 290.
  - Case 1: expected 290; actual 290
  - Case 2: expected 292; actual 292
  - Case 3: expected 290; actual 290

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
