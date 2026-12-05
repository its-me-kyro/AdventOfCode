# 2022 · Day 14: Regolith Reservoir

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/14

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Sand falls through rock paths into a cave. Count how much comes to rest, first over an open drop and then with a floor that eventually blocks the inlet.

## Part 1 — Problem
Count sand resting before falling into abyss.

### Proposed solution / implementation approach
Parse rock segments; simulate down/down-left/down-right priority until abyss.

Represent occupied cells in a sparse set. Each grain tries down, down-left, and down-right in that order. Store the current route in a stack so the next grain can reuse every unchanged step. Stop when a route descends below the deepest rock.

### Expected outcome
The two-path sample settles 24 grains before the first grain escapes.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 13 reproducible sample/custom case(s) passed; expected output(s): 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.
  - Case 1: expected 24; actual 24
  - Case 2: expected 0; actual 0
  - Case 3: expected 0; actual 0
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 0; actual 0
  - Case 8: expected 1; actual 1
  - Case 9: expected 0; actual 0
  - Case 10: expected 0; actual 0
  - Case 11: expected 0; actual 0
  - Case 12: expected 0; actual 0
  - Case 13: expected 0; actual 0
- JavaScript: sample-tested — 13 reproducible sample/custom case(s) passed; expected output(s): 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.
  - Case 1: expected 24; actual 24
  - Case 2: expected 0; actual 0
  - Case 3: expected 0; actual 0
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 0; actual 0
  - Case 8: expected 1; actual 1
  - Case 9: expected 0; actual 0
  - Case 10: expected 0; actual 0
  - Case 11: expected 0; actual 0
  - Case 12: expected 0; actual 0
  - Case 13: expected 0; actual 0
- C++: sample-tested — 13 reproducible sample/custom case(s) passed; expected output(s): 24, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0.
  - Case 1: expected 24; actual 24
  - Case 2: expected 0; actual 0
  - Case 3: expected 0; actual 0
  - Case 4: expected 0; actual 0
  - Case 5: expected 0; actual 0
  - Case 6: expected 0; actual 0
  - Case 7: expected 0; actual 0
  - Case 8: expected 1; actual 1
  - Case 9: expected 0; actual 0
  - Case 10: expected 0; actual 0
  - Case 11: expected 0; actual 0
  - Case 12: expected 0; actual 0
  - Case 13: expected 0; actual 0

## Part 2 — Problem
Count sand with infinite floor.

### Proposed solution / implementation approach
Block floor at max rock y+2 and simulate until source blocked.

Treat the row two below the deepest rock as occupied everywhere without allocating it. Count settled cells, including the final grain at the source, which empties the stack and prevents another grain from entering.

### Expected outcome
Adding the floor under the same paths settles 93 grains before the source fills.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 13 reproducible sample/custom case(s) passed; expected output(s): 93, 4, 0, 51, 62, 53, 44, 49, 64, 57, 56, 63, 67.
  - Case 1: expected 93; actual 93
  - Case 2: expected 4; actual 4
  - Case 3: expected 0; actual 0
  - Case 4: expected 51; actual 51
  - Case 5: expected 62; actual 62
  - Case 6: expected 53; actual 53
  - Case 7: expected 44; actual 44
  - Case 8: expected 49; actual 49
  - Case 9: expected 64; actual 64
  - Case 10: expected 57; actual 57
  - Case 11: expected 56; actual 56
  - Case 12: expected 63; actual 63
  - Case 13: expected 67; actual 67
- JavaScript: sample-tested — 13 reproducible sample/custom case(s) passed; expected output(s): 93, 4, 0, 51, 62, 53, 44, 49, 64, 57, 56, 63, 67.
  - Case 1: expected 93; actual 93
  - Case 2: expected 4; actual 4
  - Case 3: expected 0; actual 0
  - Case 4: expected 51; actual 51
  - Case 5: expected 62; actual 62
  - Case 6: expected 53; actual 53
  - Case 7: expected 44; actual 44
  - Case 8: expected 49; actual 49
  - Case 9: expected 64; actual 64
  - Case 10: expected 57; actual 57
  - Case 11: expected 56; actual 56
  - Case 12: expected 63; actual 63
  - Case 13: expected 67; actual 67
- C++: sample-tested — 13 reproducible sample/custom case(s) passed; expected output(s): 93, 4, 0, 51, 62, 53, 44, 49, 64, 57, 56, 63, 67.
  - Case 1: expected 93; actual 93
  - Case 2: expected 4; actual 4
  - Case 3: expected 0; actual 0
  - Case 4: expected 51; actual 51
  - Case 5: expected 62; actual 62
  - Case 6: expected 53; actual 53
  - Case 7: expected 44; actual 44
  - Case 8: expected 49; actual 49
  - Case 9: expected 64; actual 64
  - Case 10: expected 57; actual 57
  - Case 11: expected 56; actual 56
  - Case 12: expected 63; actual 63
  - Case 13: expected 67; actual 67

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
