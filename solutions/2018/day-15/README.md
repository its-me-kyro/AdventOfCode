# 2018 · Day 15: Beverage Bandits

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/15

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Two familiar factions meet in an underground cavern. The narrow corridors make carefully ordered turns just as important as the attack strength.

## Part 1 — Problem
Compute battle outcome.

### Proposed solution / implementation approach
Simulate rounds in reading order; BFS move by distance and reading-order ties; attack lowest HP with ties.

Simulate full rounds in reading order. For a mover, breadth-first search finds the alternate squares adjacent to opponents. Choose the nearest target in reading order, then use a reverse breadth-first search to choose the first step in reading order. Attack the adjacent enemy with least health, breaking ties by reading order. Count a round only if every surviving unit scheduled in that round gets a turn.

### Expected outcome
The public mixed-army example yields 27730. The custom E–G–E corridor yields 9933 and checks that a round interrupted before the second elf acts is not counted.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 27730, 39514, 134, 134, 9933.
  - Case 1: expected 27730; actual 27730
  - Case 2: expected 39514; actual 39514
  - Case 3: expected 134; actual 134
  - Case 4: expected 134; actual 134
  - Case 5: expected 9933; actual 9933
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 27730, 39514, 134, 134, 9933.
  - Case 1: expected 27730; actual 27730
  - Case 2: expected 39514; actual 39514
  - Case 3: expected 134; actual 134
  - Case 4: expected 134; actual 134
  - Case 5: expected 9933; actual 9933
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 27730, 39514, 134, 134, 9933.
  - Case 1: expected 27730; actual 27730
  - Case 2: expected 39514; actual 39514
  - Case 3: expected 134; actual 134
  - Case 4: expected 134; actual 134
  - Case 5: expected 9933; actual 9933

## Part 2 — Problem
Find smallest elf attack power with no elf deaths.

### Proposed solution / implementation approach
Rerun battle for increasing attack power, abort on elf death.

Try elf power from its base value upward, stopping each attempted battle at the first elf death. This exhaustive ordering does not depend on monotonicity. A power of 200 is sufficient for a one-hit kill, so higher powers cannot alter any combat decisions.

### Expected outcome
The first public example yields 4988 without losing an elf. In the custom G–E corridor, power 3 loses the elf and power 4 wins with an outcome of 2500.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 4988, 31284, 134, 2500, 9933.
  - Case 1: expected 4988; actual 4988
  - Case 2: expected 31284; actual 31284
  - Case 3: expected 134; actual 134
  - Case 4: expected 2500; actual 2500
  - Case 5: expected 9933; actual 9933
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 4988, 31284, 134, 2500, 9933.
  - Case 1: expected 4988; actual 4988
  - Case 2: expected 31284; actual 31284
  - Case 3: expected 134; actual 134
  - Case 4: expected 2500; actual 2500
  - Case 5: expected 9933; actual 9933
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 4988, 31284, 134, 2500, 9933.
  - Case 1: expected 4988; actual 4988
  - Case 2: expected 31284; actual 31284
  - Case 3: expected 134; actual 134
  - Case 4: expected 2500; actual 2500
  - Case 5: expected 9933; actual 9933

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
