# 2015 · Day 13: Knights of the Dinner Table

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2015/day/13

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A holiday dinner needs a seating chart. Guests have different reactions to specific neighbors, so the plan should maximize their total happiness around a circular table.

## Part 1 — Problem
Maximize circular seating happiness.

### Proposed solution / implementation approach
Combine directed edge weights and enumerate permutations fixing one guest.

Convert each directed preference to a signed value: gaining happiness is positive, and losing it is negative. A neighboring pair contributes both directed values, so combine them into one symmetric edge weight. Fix any one guest at the first position to remove rotational duplicates, then enumerate arrangements of everyone else. Sum the weights along the full circle, including the edge back to the starting guest. Track the largest score from a negative-safe initial value; zero may not be attainable. This method visits factorially many arrangements but is suitable for the small guest lists in this puzzle.

### Expected outcome
The four-guest sample weights give a maximum of 330. A separate all-negative three-guest fixture gives −12.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 330, -12.
  - Case 1: expected 330; actual 330
  - Case 2: expected -12; actual -12
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 330, -12.
  - Case 1: expected 330; actual 330
  - Case 2: expected -12; actual -12
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 330, -12.
  - Case 1: expected 330; actual 330
  - Case 2: expected -12; actual -12

## Part 2 — Problem
Include a neutral extra guest.

### Proposed solution / implementation approach
Add zero-weight edges to self and repeat.

Insert a new guest whose preference is zero in both directions for every other attendee, then repeat the circular search. Placing that guest removes the contribution of the old adjacency between their two neighbors. Do not assume the best seating from Part 1 is still best once an edge is removed; rescore the complete arrangements with the extra guest.

### Expected outcome
With a neutral guest added, those same four-guest weights give 286. The all-negative three-guest fixture improves to −6.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 286, -6.
  - Case 1: expected 286; actual 286
  - Case 2: expected -6; actual -6
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 286, -6.
  - Case 1: expected 286; actual 286
  - Case 2: expected -6; actual -6
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 286, -6.
  - Case 1: expected 286; actual 286
  - Case 2: expected -6; actual -6

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
