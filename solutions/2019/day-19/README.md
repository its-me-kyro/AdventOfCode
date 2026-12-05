# 2019 · Day 19: Tractor Beam

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/19

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A drone can test coordinates inside an invisible tractor beam. The first task measures the beam close to the origin; the second places a square inside it.

## Part 1 — Problem
Count affected points in 50x50 region.

### Proposed solution / implementation approach
Run fresh VM for each coordinate, count output one.

Pass each pair of nonnegative coordinates in the requested square to a fresh Intcode machine. Sum the resulting single-bit beam responses.

### Expected outcome
An independent diagonal beam defined by y ≤ x ≤ y+200 contains 1275 coordinates in the default 50×50 scan.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1275, 24.
  - Case 1: expected 1275; actual 1275
  - Case 2: expected 24; actual 24; arguments: --scan 8
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1275, 24.
  - Case 1: expected 1275; actual 1275
  - Case 2: expected 24; actual 24; arguments: --scan 8
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1275, 24.
  - Case 1: expected 1275; actual 1275
  - Case 2: expected 24; actual 24; arguments: --scan 8

## Part 2 — Problem
Find top-left of 100x100 fitting square.

### Proposed solution / implementation approach
Track monotone beam edges by row; test opposite corner and validate fit.

For the puzzle's contiguous beam with nondecreasing row boundaries, scan possible bottom rows and carry the left-edge coordinate forward. A candidate whose bottom-left corner follows that edge fits when its top-right corner is also inside the beam.

### Expected outcome
In that same independent beam, the first 100×100 square has top-left (99,0), encoded as 990000.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 990000, 50003.
  - Case 1: expected 990000; actual 990000
  - Case 2: expected 50003; actual 50003; arguments: --size 3
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 990000, 50003.
  - Case 1: expected 990000; actual 990000
  - Case 2: expected 50003; actual 50003; arguments: --size 3
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 990000, 50003.
  - Case 1: expected 990000; actual 990000
  - Case 2: expected 50003; actual 50003; arguments: --size 3

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
