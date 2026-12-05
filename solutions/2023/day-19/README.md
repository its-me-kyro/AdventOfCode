# 2023 · Day 19: Aplenty

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/19

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A factory routes categorized components through a set of decision lists. Trace given components first, then count every set of ratings that would be accepted.

## Part 1 — Problem
Sum ratings of parts accepted by workflows.

### Proposed solution / implementation approach
Evaluate ordered conditional rules from in to A/R.

Start each component at the workflow named in and take its first matching rule. Continue until it reaches acceptance or rejection, and add the four ratings only for accepted components.

### Expected outcome
Routing the published five parts produces an accepted rating sum of 19114.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 19114, 3456, 5300, 0, 7500, 5425.
  - Case 1: expected 19114; actual 19114
  - Case 2: expected 3456; actual 3456
  - Case 3: expected 5300; actual 5300
  - Case 4: expected 0; actual 0
  - Case 5: expected 7500; actual 7500
  - Case 6: expected 5425; actual 5425
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 19114, 3456, 5300, 0, 7500, 5425.
  - Case 1: expected 19114; actual 19114
  - Case 2: expected 3456; actual 3456
  - Case 3: expected 5300; actual 5300
  - Case 4: expected 0; actual 0
  - Case 5: expected 7500; actual 7500
  - Case 6: expected 5425; actual 5425
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 19114, 3456, 5300, 0, 7500, 5425.
  - Case 1: expected 19114; actual 19114
  - Case 2: expected 3456; actual 3456
  - Case 3: expected 5300; actual 5300
  - Case 4: expected 0; actual 0
  - Case 5: expected 7500; actual 7500
  - Case 6: expected 5425; actual 5425

## Part 2 — Problem
Count all accepted x/m/a/s values from 1 to 4000.

### Proposed solution / implementation approach
Recursively split hyperrectangles on thresholds, sum accepted volumes.

Start with a four-dimensional box of inclusive rating ranges. Apply each rule by splitting one axis into the matching and nonmatching intervals. Route the matching piece and continue the next rule only on the complement. Accepted pieces are disjoint, so sum their volumes.

### Expected outcome
The same workflow rules accept 167409079868000 combinations over ratings from 1 to 4000.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 167409079868000, 276, 425, 0, 625, 450, 9150625000000000000.
  - Case 1: expected 167409079868000; actual 167409079868000
  - Case 2: expected 276; actual 276; arguments: --limit 5
  - Case 3: expected 425; actual 425; arguments: --limit 5
  - Case 4: expected 0; actual 0; arguments: --limit 5
  - Case 5: expected 625; actual 625; arguments: --limit 5
  - Case 6: expected 450; actual 450; arguments: --limit 5
  - Case 7: expected 9150625000000000000; actual 9150625000000000000; arguments: --limit 55000
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 167409079868000, 276, 425, 0, 625, 450, 9150625000000000000.
  - Case 1: expected 167409079868000; actual 167409079868000
  - Case 2: expected 276; actual 276; arguments: --limit 5
  - Case 3: expected 425; actual 425; arguments: --limit 5
  - Case 4: expected 0; actual 0; arguments: --limit 5
  - Case 5: expected 625; actual 625; arguments: --limit 5
  - Case 6: expected 450; actual 450; arguments: --limit 5
  - Case 7: expected 9150625000000000000; actual 9150625000000000000; arguments: --limit 55000
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 167409079868000, 276, 425, 0, 625, 450, 9150625000000000000.
  - Case 1: expected 167409079868000; actual 167409079868000
  - Case 2: expected 276; actual 276; arguments: --limit 5
  - Case 3: expected 425; actual 425; arguments: --limit 5
  - Case 4: expected 0; actual 0; arguments: --limit 5
  - Case 5: expected 625; actual 625; arguments: --limit 5
  - Case 6: expected 450; actual 450; arguments: --limit 5
  - Case 7: expected 9150625000000000000; actual 9150625000000000000; arguments: --limit 55000

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
