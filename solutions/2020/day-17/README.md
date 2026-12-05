# 2020 · Day 17: Conway Cubes

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/17

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A flat pattern seeds a larger grid. Cubes switch on or off together based on their neighbors, and the same rules are then applied in an extra dimension.

## Part 1 — Problem
Count active cells after six 3D cycles.

### Proposed solution / implementation approach
Count sparse neighbor frequencies and apply survival/birth rules.

Store only active coordinates. For each cycle, count the neighbors contributed by every active cube, then construct a new set: an inactive cube is born with three active neighbors, and an active one survives with two or three. Count the active cubes after six cycles in three dimensions.

### Expected outcome
The three-row seed .#., ..#, ### has 112 active cubes after six 3D cycles.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 112.
  - Case 1: expected 112; actual 112
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 112.
  - Case 1: expected 112; actual 112
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 112.
  - Case 1: expected 112; actual 112

## Part 2 — Problem
Use 4D hypercubes.

### Proposed solution / implementation approach
Generate 80 offsets and reuse sparse counter simulation.

Add a fourth coordinate initially set to zero. Count neighbors using all 80 nonzero combinations of the four offsets in −1, 0, and 1. The same birth and survival rules apply for six cycles.

### Expected outcome
The same seed has 848 active cubes after six 4D cycles.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 848.
  - Case 1: expected 848; actual 848
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 848.
  - Case 1: expected 848; actual 848
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 848.
  - Case 1: expected 848; actual 848

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
