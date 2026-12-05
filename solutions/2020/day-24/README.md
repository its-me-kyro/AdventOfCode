# 2020 · Day 24: Lobby Layout

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/24

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Routes across a floor identify hexagonal tiles that should be flipped. Once the routes are complete, the black tiles evolve each day by rules based on nearby colors.

## Part 1 — Problem
Count black hex tiles after flips.

### Proposed solution / implementation approach
Parse directions in axial coordinates and toggle membership.

Represent each tile by two axial coordinates, and map each of the six direction tokens to a fixed step. Follow each line from the origin and toggle its destination in a set of black tiles. Repeated visits can cancel earlier flips.

### Expected outcome
The custom one-route input e leaves 1 black tile immediately after flipping.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1.
  - Case 1: expected 1; actual 1
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1.
  - Case 1: expected 1; actual 1
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 1.
  - Case 1: expected 1; actual 1

## Part 2 — Problem
Simulate 100 days.

### Proposed solution / implementation approach
Count six-neighbor black frequencies and apply tile rules.

Count neighbors for every black tile and its six adjacent tiles. A black tile survives with one or two black neighbors; a white tile becomes black with exactly two. Build the next day's set together and repeat 100 times.

### Expected outcome
The lone black tile in the e fixture has no neighbors, so after 100 days the count is 0.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 0.
  - Case 1: expected 0; actual 0
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 0.
  - Case 1: expected 0; actual 0
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 0.
  - Case 1: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
