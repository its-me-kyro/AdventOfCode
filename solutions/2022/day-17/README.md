# 2022 · Day 17: Pyroclastic Flow

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/17

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Rocks fall into a narrow chamber while jets push them sideways. You need the height after both an ordinary run and a trillion falling rocks.

## Part 1 — Problem
Find tower height after 2022 rocks.

### Proposed solution / implementation approach
Simulate falling shapes with cyclic jets and collision checks.

Represent each occupied row by seven bits. Put each of the five recurring shapes above the pile, trying the next lateral jet before each downward move. Settle the shape as soon as its next downward move would intersect the floor or another rock.

### Expected outcome
The published jet pattern reaches height 3068 after 2022 rocks.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 3068, 4448, 1301, 2415, 4481, 0, 12.
  - Case 1: expected 3068; actual 3068
  - Case 2: expected 4448; actual 4448; arguments: --rocks 2022
  - Case 3: expected 1301; actual 1301; arguments: --rocks 501
  - Case 4: expected 2415; actual 2415; arguments: --rocks 1342
  - Case 5: expected 4481; actual 4481; arguments: --rocks 3200
  - Case 6: expected 0; actual 0; arguments: --rocks 0
  - Case 7: expected 12; actual 12; arguments: --rocks 6
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 3068, 4448, 1301, 2415, 4481, 0, 12.
  - Case 1: expected 3068; actual 3068
  - Case 2: expected 4448; actual 4448; arguments: --rocks 2022
  - Case 3: expected 1301; actual 1301; arguments: --rocks 501
  - Case 4: expected 2415; actual 2415; arguments: --rocks 1342
  - Case 5: expected 4481; actual 4481; arguments: --rocks 3200
  - Case 6: expected 0; actual 0; arguments: --rocks 0
  - Case 7: expected 12; actual 12; arguments: --rocks 6
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 3068, 4448, 1301, 2415, 4481, 0, 12.
  - Case 1: expected 3068; actual 3068
  - Case 2: expected 4448; actual 4448; arguments: --rocks 2022
  - Case 3: expected 1301; actual 1301; arguments: --rocks 501
  - Case 4: expected 2415; actual 2415; arguments: --rocks 1342
  - Case 5: expected 4481; actual 4481; arguments: --rocks 3200
  - Case 6: expected 0; actual 0; arguments: --rocks 0
  - Case 7: expected 12; actual 12; arguments: --rocks 6

## Part 2 — Problem
Find height after trillion rocks.

### Proposed solution / implementation approach
Detect cycle of shape index, jet index and canonical reachable top contour; skip repeated periods.

A matching shape index, jet index and top window proposes a repeated period. To certify it, inspect the collision-query history and require every query during that period to stay within the window at its start. The same observed window and phases then reproduce exactly the same moves after translation, so whole periods can be skipped. Grow the window when queries reveal a deeper dependency.

### Expected outcome
The same pattern reaches height 1514285714288 after one trillion rocks.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 1514285714288, 4448, 1301, 2415, 4481, 0, 12.
  - Case 1: expected 1514285714288; actual 1514285714288
  - Case 2: expected 4448; actual 4448; arguments: --rocks 2022
  - Case 3: expected 1301; actual 1301; arguments: --rocks 501
  - Case 4: expected 2415; actual 2415; arguments: --rocks 1342
  - Case 5: expected 4481; actual 4481; arguments: --rocks 3200
  - Case 6: expected 0; actual 0; arguments: --rocks 0
  - Case 7: expected 12; actual 12; arguments: --rocks 6
- JavaScript: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 1514285714288, 4448, 1301, 2415, 4481, 0, 12.
  - Case 1: expected 1514285714288; actual 1514285714288
  - Case 2: expected 4448; actual 4448; arguments: --rocks 2022
  - Case 3: expected 1301; actual 1301; arguments: --rocks 501
  - Case 4: expected 2415; actual 2415; arguments: --rocks 1342
  - Case 5: expected 4481; actual 4481; arguments: --rocks 3200
  - Case 6: expected 0; actual 0; arguments: --rocks 0
  - Case 7: expected 12; actual 12; arguments: --rocks 6
- C++: sample-tested — 7 reproducible sample/custom case(s) passed; expected output(s): 1514285714288, 4448, 1301, 2415, 4481, 0, 12.
  - Case 1: expected 1514285714288; actual 1514285714288
  - Case 2: expected 4448; actual 4448; arguments: --rocks 2022
  - Case 3: expected 1301; actual 1301; arguments: --rocks 501
  - Case 4: expected 2415; actual 2415; arguments: --rocks 1342
  - Case 5: expected 4481; actual 4481; arguments: --rocks 3200
  - Case 6: expected 0; actual 0; arguments: --rocks 0
  - Case 7: expected 12; actual 12; arguments: --rocks 6

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
