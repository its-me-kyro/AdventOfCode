# 2019 · Day 03: Crossed Wires

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/3

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Two wires snake away from the same starting point. Find their nearest crossing and then the crossing reached in the fewest wire steps.

## Part 1 — Problem
Find nearest wire intersection.

### Proposed solution / implementation approach
Trace both wires from origin into coordinate sets, exclude origin.

Trace each wire one grid step at a time. Intersect the visited positions, exclude the origin, and minimize the sum of the absolute coordinate offsets.

### Expected outcome
The short two-wire sample has a crossing six blocks from the origin.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 6, 159.
  - Case 1: expected 6; actual 6
  - Case 2: expected 159; actual 159
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 6, 159.
  - Case 1: expected 6; actual 6
  - Case 2: expected 159; actual 159
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 6, 159.
  - Case 1: expected 6; actual 6
  - Case 2: expected 159; actual 159

## Part 2 — Problem
Find intersection with smallest combined steps.

### Proposed solution / implementation approach
Store first visit step for each wire and minimize summed steps.

Record the earliest step count for each visited point on each wire. At each non-origin intersection, add the two counts and keep the smallest sum.

### Expected outcome
The same example reaches its fastest crossing after 30 combined steps.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 30, 610.
  - Case 1: expected 30; actual 30
  - Case 2: expected 610; actual 610
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 30, 610.
  - Case 1: expected 30; actual 30
  - Case 2: expected 610; actual 610
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 30, 610.
  - Case 1: expected 30; actual 30
  - Case 2: expected 610; actual 610

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
