# 2021 · Day 15: Chiton

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/15

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
As the submarine approaches a cave exit, a map of chiton risk helps choose a safer route through the narrow passage.

## Part 1 — Problem
Find minimum risk path.

### Proposed solution / implementation approach
Dijkstra on grid with entering-cell cost, exclude start risk.

Treat cells as vertices with four orthogonal neighbors. Moving into a cell pays that cell’s risk, so start with distance zero and use Dijkstra’s queue ordered by accumulated risk. The first valid queue entry for the destination is optimal because all edge costs are positive.

### Expected outcome
The published 10×10 risk map has minimum risk 40.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 40, 0, 3, 6.
  - Case 1: expected 40; actual 40
  - Case 2: expected 0; actual 0
  - Case 3: expected 3; actual 3
  - Case 4: expected 6; actual 6
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 40, 0, 3, 6.
  - Case 1: expected 40; actual 40
  - Case 2: expected 0; actual 0
  - Case 3: expected 3; actual 3
  - Case 4: expected 6; actual 6
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 40, 0, 3, 6.
  - Case 1: expected 40; actual 40
  - Case 2: expected 0; actual 0
  - Case 3: expected 3; actual 3
  - Case 4: expected 6; actual 6

## Part 2 — Problem
Find risk in 5x tiled grid.

### Proposed solution / implementation approach
Compute wrapped risk from base cell and tile offsets, reuse Dijkstra.

Apply the same search to a virtual five-by-five tiling. Derive each destination risk from its base cell and tile offsets; every step past nine wraps back to one. This avoids storing a separate expanded risk grid.

### Expected outcome
The virtual 50×50 expansion of the same map has minimum risk 315.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 315, 37, 105, 96.
  - Case 1: expected 315; actual 315
  - Case 2: expected 37; actual 37
  - Case 3: expected 105; actual 105
  - Case 4: expected 96; actual 96
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 315, 37, 105, 96.
  - Case 1: expected 315; actual 315
  - Case 2: expected 37; actual 37
  - Case 3: expected 105; actual 105
  - Case 4: expected 96; actual 96
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 315, 37, 105, 96.
  - Case 1: expected 315; actual 315
  - Case 2: expected 37; actual 37
  - Case 3: expected 105; actual 105
  - Case 4: expected 96; actual 96

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
