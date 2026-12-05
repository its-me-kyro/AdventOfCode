# 2021 · Day 20: Trench Map

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/20

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The submarine crew wants a usable map of the trench floor. A noisy scanner image can be sharpened by applying the same lookup rule throughout the plane.

## Part 1 — Problem
Count lit pixels after two enhancements.

### Proposed solution / implementation approach
Track finite region plus infinite background bit, use 9-bit lookup and update background.

Read the nine pixels in each 3 × 3 neighborhood from upper left to lower right and use the resulting binary number to look up the output pixel. Track the value of the infinite background and only retain points that differ from it. After one step, differences can only occur within one cell of the old bounding box. Use table entry 0 or 511 to update the exterior before the next step.

### Expected outcome
The published 5 × 5 example has 35 lit pixels after two steps. All three implementations reproduced it.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 55, 4, 5, infinite, 21, 0.
  - Case 1: expected 55; actual 55
  - Case 2: expected 4; actual 4
  - Case 3: expected 5; actual 5
  - Case 4: expected infinite; actual infinite
  - Case 5: expected 21; actual 21
  - Case 6: expected 0; actual 0
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 55, 4, 5, infinite, 21, 0.
  - Case 1: expected 55; actual 55
  - Case 2: expected 4; actual 4
  - Case 3: expected 5; actual 5
  - Case 4: expected infinite; actual infinite
  - Case 5: expected 21; actual 21
  - Case 6: expected 0; actual 0
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 55, 4, 5, infinite, 21, 0.
  - Case 1: expected 55; actual 55
  - Case 2: expected 4; actual 4
  - Case 3: expected 5; actual 5
  - Case 4: expected infinite; actual infinite
  - Case 5: expected 21; actual 21
  - Case 6: expected 0; actual 0

## Part 2 — Problem
Count after fifty steps.

### Proposed solution / implementation approach
Continue same infinite-background-aware simulation.

Repeat that update for fifty steps. A lit exterior means infinitely many lit pixels, even if the set of exceptions is small, so count the exceptions only when the final exterior is dark. If there are no exceptions, the whole plane stays uniform and only the exterior value needs to change.

### Expected outcome
The same published example has 3351 lit pixels after fifty steps. All three implementations reproduced it.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 10807, 4, 5, infinite, 3078, 0.
  - Case 1: expected 10807; actual 10807
  - Case 2: expected 4; actual 4
  - Case 3: expected 5; actual 5
  - Case 4: expected infinite; actual infinite
  - Case 5: expected 3078; actual 3078
  - Case 6: expected 0; actual 0
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 10807, 4, 5, infinite, 3078, 0.
  - Case 1: expected 10807; actual 10807
  - Case 2: expected 4; actual 4
  - Case 3: expected 5; actual 5
  - Case 4: expected infinite; actual infinite
  - Case 5: expected 3078; actual 3078
  - Case 6: expected 0; actual 0
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 10807, 4, 5, infinite, 3078, 0.
  - Case 1: expected 10807; actual 10807
  - Case 2: expected 4; actual 4
  - Case 3: expected 5; actual 5
  - Case 4: expected infinite; actual infinite
  - Case 5: expected 3078; actual 3078
  - Case 6: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
