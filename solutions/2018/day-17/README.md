# 2018 · Day 17: Reservoir Research

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/17

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Water springs into a landscape of clay veins and channels. Track both the paths it reaches and the pools that remain when flowing water drains away.

## Part 1 — Problem
Count water reached within clay y-range.

### Proposed solution / implementation approach
Flow downward until blocked, spread sideways; fill rows only if bounded, recurse on spills.

Process each falling stream with a stack of positions and pending operations. Spread sideways only when the cell directly below supports water, and start a lower stream at any reachable edge. Count all reached cells between the shallowest and deepest clay rows, including settled pools.

### Expected outcome
The public multi-basin layout has 57 reached tiles. A custom depth-4500 basin exercises the same rules without recursion and has 13499 reached tiles.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 57, 8, 2, 13499, 35, 31, 46, 50.
  - Case 1: expected 57; actual 57
  - Case 2: expected 8; actual 8
  - Case 3: expected 2; actual 2
  - Case 4: expected 13499; actual 13499
  - Case 5: expected 35; actual 35
  - Case 6: expected 31; actual 31
  - Case 7: expected 46; actual 46
  - Case 8: expected 50; actual 50
- JavaScript: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 57, 8, 2, 13499, 35, 31, 46, 50.
  - Case 1: expected 57; actual 57
  - Case 2: expected 8; actual 8
  - Case 3: expected 2; actual 2
  - Case 4: expected 13499; actual 13499
  - Case 5: expected 35; actual 35
  - Case 6: expected 31; actual 31
  - Case 7: expected 46; actual 46
  - Case 8: expected 50; actual 50
- C++: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 57, 8, 2, 13499, 35, 31, 46, 50.
  - Case 1: expected 57; actual 57
  - Case 2: expected 8; actual 8
  - Case 3: expected 2; actual 2
  - Case 4: expected 13499; actual 13499
  - Case 5: expected 35; actual 35
  - Case 6: expected 31; actual 31
  - Case 7: expected 46; actual 46
  - Case 8: expected 50; actual 50

## Part 2 — Problem
Count retained still water.

### Proposed solution / implementation approach
Count settled cells, not flowing cells.

Mark a row segment as settled only when clay blocks both sides and each cell has clay or settled water below it. These new settled cells can support another row. Count only the marked settled cells within the clay range.

### Expected outcome
The public layout retains 29 tiles. A one-tile-wide custom basin with a floor at depth 3 retains 2 tiles.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 29, 2, 0, 4499, 3, 8, 7, 21.
  - Case 1: expected 29; actual 29
  - Case 2: expected 2; actual 2
  - Case 3: expected 0; actual 0
  - Case 4: expected 4499; actual 4499
  - Case 5: expected 3; actual 3
  - Case 6: expected 8; actual 8
  - Case 7: expected 7; actual 7
  - Case 8: expected 21; actual 21
- JavaScript: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 29, 2, 0, 4499, 3, 8, 7, 21.
  - Case 1: expected 29; actual 29
  - Case 2: expected 2; actual 2
  - Case 3: expected 0; actual 0
  - Case 4: expected 4499; actual 4499
  - Case 5: expected 3; actual 3
  - Case 6: expected 8; actual 8
  - Case 7: expected 7; actual 7
  - Case 8: expected 21; actual 21
- C++: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 29, 2, 0, 4499, 3, 8, 7, 21.
  - Case 1: expected 29; actual 29
  - Case 2: expected 2; actual 2
  - Case 3: expected 0; actual 0
  - Case 4: expected 4499; actual 4499
  - Case 5: expected 3; actual 3
  - Case 6: expected 8; actual 8
  - Case 7: expected 7; actual 7
  - Case 8: expected 21; actual 21

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
