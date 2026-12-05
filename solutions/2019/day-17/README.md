# 2019 · Day 17: Set and Forget

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/17

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The ship has a vacuum robot whose camera shows a network of scaffold. First map the intersections, then give the robot a short program to cover the scaffold.

## Part 1 — Problem
Sum scaffold intersection alignment parameters.

### Proposed solution / implementation approach
Run ASCII camera, parse grid and find four-neighbor scaffold intersections.

Run the camera program and read its ASCII grid. Treat the robot itself as standing on scaffold. A cell contributes its horizontal position times its vertical position only if all four neighboring cells are also scaffold.

### Expected outcome
An independent cross centered on the robot at (2,2) has alignment sum 4.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 0.
  - Case 1: expected 4; actual 4
  - Case 2: expected 0; actual 0
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 0.
  - Case 1: expected 4; actual 4
  - Case 2: expected 0; actual 0
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 4, 0.
  - Case 1: expected 4; actual 4
  - Case 2: expected 0; actual 0

## Part 2 — Problem
Collect dust after movement program.

### Proposed solution / implementation approach
Trace route, backtrack compression into main and A/B/C routines with length limits, feed VM.

Trace possible left or right turns followed by positive step counts, recording visited scaffold positions. Compress a complete trace into a main sequence of A/B/C calls and at most three reusable routines, each limited to 20 characters. Encode the accepted program as ASCII and rerun the Intcode machine in movement mode.

### Expected outcome
An independent vacuum VM checks all five submitted program lines for a two-turn route and reports 12001 only when they match.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 12001, 8017.
  - Case 1: expected 12001; actual 12001
  - Case 2: expected 8017; actual 8017
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 12001, 8017.
  - Case 1: expected 12001; actual 12001
  - Case 2: expected 8017; actual 8017
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 12001, 8017.
  - Case 1: expected 12001; actual 12001
  - Case 2: expected 8017; actual 8017

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
