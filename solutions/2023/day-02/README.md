# 2023 · Day 02: Cube Conundrum

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/2

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A game reveals handfuls of colored cubes from a bag. Determine which games are possible and the smallest inventory consistent with each game.

## Part 1 — Problem
Sum IDs of games possible with given cube limits.

### Proposed solution / implementation approach
Parse draws, compare maximum of each color to limits.

Parse each handful and compare the color counts with the given limits. Add the game number only when every handful can be drawn from the allowed inventory.

### Expected outcome
The first reproducible fixture gives 8. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 8.
  - Case 1: expected 8; actual 8
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 8.
  - Case 1: expected 8; actual 8
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 8.
  - Case 1: expected 8; actual 8

## Part 2 — Problem
Sum powers of minimum required sets.

### Proposed solution / implementation approach
Multiply per-game maxima of red, green and blue.

For each color, remember the greatest count that appears in any handful. Those maxima are both necessary and sufficient for the minimum bag, whose power is their product.

### Expected outcome
The first reproducible fixture gives 2286. Exact fixture input is recorded in the test suite.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2286.
  - Case 1: expected 2286; actual 2286
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2286.
  - Case 1: expected 2286; actual 2286
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 2286.
  - Case 1: expected 2286; actual 2286

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
