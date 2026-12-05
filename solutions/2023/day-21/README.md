# 2023 · Day 21: Step Counter

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/21

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A gardener marks a starting plot and sets a walking limit. What looks like a small map later turns out to repeat in every direction.

## Part 1 — Problem
Count reachable garden positions after 64 steps.

### Proposed solution / implementation approach
Iterate frontier sets with exact step count.

From the start, build the exact next-step set of free positions inside the rectangular board. Replace the old set each time, so merely reaching a cell earlier does not count unless it can also be reached on the requested step.

### Expected outcome
At six steps the published finite garden has 16 reachable plots.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 16, 3.
  - Case 1: expected 16; actual 16; arguments: --steps 6
  - Case 2: expected 3; actual 3; arguments: --steps 2
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 16, 3.
  - Case 1: expected 16; actual 16; arguments: --steps 6
  - Case 2: expected 3; actual 3; arguments: --steps 2
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 16, 3.
  - Case 1: expected 16; actual 16; arguments: --steps 6
  - Case 2: expected 3; actual 3; arguments: --steps 2

## Part 2 — Problem
Count on infinite repeated tile after huge step count.

### Proposed solution / implementation approach
Sample counts at target residue modulo tile period, verify stable quadratic differences before extrapolating.

Index walls by wrapped coordinates but keep visited positions in the physical infinite grid. First-distance BFS gives parity totals because a traversable edge permits spending two extra steps. For large centered odd tiles, sample the target residue and check that the expanding region reaches all four directions, then require five stable second differences and two extra matching samples before extrapolating. If the checks cannot establish the model within the sampling guard, report that rather than guessing.

### Expected outcome
The repeating published example yields 16733044 plots after 5000 steps. The default step count is also exercised on an independently computed open-plane case.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 16, 50, 1594, 6536, 167004, 668697, 16733044, 702322399865956, 0, 31, 1002001.
  - Case 1: expected 16; actual 16; arguments: --steps 6
  - Case 2: expected 50; actual 50; arguments: --steps 10
  - Case 3: expected 1594; actual 1594; arguments: --steps 50
  - Case 4: expected 6536; actual 6536; arguments: --steps 100
  - Case 5: expected 167004; actual 167004; arguments: --steps 500
  - Case 6: expected 668697; actual 668697; arguments: --steps 1000
  - Case 7: expected 16733044; actual 16733044; arguments: --steps 5000
  - Case 8: expected 702322399865956; actual 702322399865956
  - Case 9: expected 0; actual 0; arguments: --steps 2
  - Case 10: expected 31; actual 31; arguments: --steps 30
  - Case 11: expected 1002001; actual 1002001; arguments: --steps 1000
- JavaScript: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 16, 50, 1594, 6536, 167004, 668697, 16733044, 702322399865956, 0, 31, 1002001.
  - Case 1: expected 16; actual 16; arguments: --steps 6
  - Case 2: expected 50; actual 50; arguments: --steps 10
  - Case 3: expected 1594; actual 1594; arguments: --steps 50
  - Case 4: expected 6536; actual 6536; arguments: --steps 100
  - Case 5: expected 167004; actual 167004; arguments: --steps 500
  - Case 6: expected 668697; actual 668697; arguments: --steps 1000
  - Case 7: expected 16733044; actual 16733044; arguments: --steps 5000
  - Case 8: expected 702322399865956; actual 702322399865956
  - Case 9: expected 0; actual 0; arguments: --steps 2
  - Case 10: expected 31; actual 31; arguments: --steps 30
  - Case 11: expected 1002001; actual 1002001; arguments: --steps 1000
- C++: sample-tested — 11 reproducible sample/custom case(s) passed; expected output(s): 16, 50, 1594, 6536, 167004, 668697, 16733044, 702322399865956, 0, 31, 1002001.
  - Case 1: expected 16; actual 16; arguments: --steps 6
  - Case 2: expected 50; actual 50; arguments: --steps 10
  - Case 3: expected 1594; actual 1594; arguments: --steps 50
  - Case 4: expected 6536; actual 6536; arguments: --steps 100
  - Case 5: expected 167004; actual 167004; arguments: --steps 500
  - Case 6: expected 668697; actual 668697; arguments: --steps 1000
  - Case 7: expected 16733044; actual 16733044; arguments: --steps 5000
  - Case 8: expected 702322399865956; actual 702322399865956
  - Case 9: expected 0; actual 0; arguments: --steps 2
  - Case 10: expected 31; actual 31; arguments: --steps 30
  - Case 11: expected 1002001; actual 1002001; arguments: --steps 1000

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
