# 2017 · Day 21: Fractal Art

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2017/day/21

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
An image-making program enlarges a tiny pattern using a rulebook. It first divides the image into tiles, then replaces each tile with a larger one.

## Part 1 — Problem
Count lit pixels after five enhancement rounds.

### Proposed solution / implementation approach
Index rules by rotations/reflections, split grid into 2 or 3 blocks and stitch outputs.

Precompute all rotations and reflections of every rule input, preserving one unchanged output tile for all of them. If the image side is even, divide it into 2-by-2 tiles, otherwise into 3-by-3 tiles. Replace each tile and join the result in its original row and column order. Count lit cells after five rounds.

### Expected outcome
The public two-rule example produces 12 lit cells after two iterations. An always-lit custom rulebook yields 324 at the default five rounds.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 12, 324, 5.
  - Case 1: expected 12; actual 12; arguments: --steps 2
  - Case 2: expected 324; actual 324
  - Case 3: expected 5; actual 5; arguments: --steps 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 12, 324, 5.
  - Case 1: expected 12; actual 12; arguments: --steps 2
  - Case 2: expected 324; actual 324
  - Case 3: expected 5; actual 5; arguments: --steps 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 12, 324, 5.
  - Case 1: expected 12; actual 12; arguments: --steps 2
  - Case 2: expected 324; actual 324
  - Case 3: expected 5; actual 5; arguments: --steps 0

## Part 2 — Problem
Run eighteen rounds.

### Proposed solution / implementation approach
Repeat the exact symmetry-rule tile assembly for eighteen rounds and count the final lit pixels.

Use the same lookup and assembly procedure for eighteen rounds. Building rows from adjacent output tiles keeps enough state to construct the exact final grid; only then count lit cells. The --steps option supports shorter reproducible examples without changing the default.

### Expected outcome
The custom always-lit rulebook yields 4,782,969 lit cells after the default eighteen rounds.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 12, 4782969, 5.
  - Case 1: expected 12; actual 12; arguments: --steps 2
  - Case 2: expected 4782969; actual 4782969
  - Case 3: expected 5; actual 5; arguments: --steps 0
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 12, 4782969, 5.
  - Case 1: expected 12; actual 12; arguments: --steps 2
  - Case 2: expected 4782969; actual 4782969
  - Case 3: expected 5; actual 5; arguments: --steps 0
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): 12, 4782969, 5.
  - Case 1: expected 12; actual 12; arguments: --steps 2
  - Case 2: expected 4782969; actual 4782969
  - Case 3: expected 5; actual 5; arguments: --steps 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
