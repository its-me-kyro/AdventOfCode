# 2023 · Day 16: The Floor Will Be Lava

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/16

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A light beam enters a maze of mirrors and splitters. Count the tiles it reaches, then search for the best entry along the perimeter.

## Part 1 — Problem
Count energized cells from starting beam.

### Proposed solution / implementation approach
Traverse states (cell,direction), split/reflect per tile, stop repeats.

Traverse beam states identified by cell and incoming direction. Mirrors turn the beam and crosswise splitters produce two outgoing directions. A repeated directed state has the same future, so stop traversing it and count the distinct cells seen.

### Expected outcome
The published mirror layout energizes 46 tiles when entered from the upper left heading right.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 46, 1, 3, 4, 1, 9, 6, 14.
  - Case 1: expected 46; actual 46
  - Case 2: expected 1; actual 1
  - Case 3: expected 3; actual 3
  - Case 4: expected 4; actual 4
  - Case 5: expected 1; actual 1
  - Case 6: expected 9; actual 9
  - Case 7: expected 6; actual 6
  - Case 8: expected 14; actual 14
- JavaScript: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 46, 1, 3, 4, 1, 9, 6, 14.
  - Case 1: expected 46; actual 46
  - Case 2: expected 1; actual 1
  - Case 3: expected 3; actual 3
  - Case 4: expected 4; actual 4
  - Case 5: expected 1; actual 1
  - Case 6: expected 9; actual 9
  - Case 7: expected 6; actual 6
  - Case 8: expected 14; actual 14
- C++: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 46, 1, 3, 4, 1, 9, 6, 14.
  - Case 1: expected 46; actual 46
  - Case 2: expected 1; actual 1
  - Case 3: expected 3; actual 3
  - Case 4: expected 4; actual 4
  - Case 5: expected 1; actual 1
  - Case 6: expected 9; actual 9
  - Case 7: expected 6; actual 6
  - Case 8: expected 14; actual 14

## Part 2 — Problem
Maximize energized count over boundary starts.

### Proposed solution / implementation approach
Run traversal from all inward-facing border entries.

Try every inward-facing start on each edge and run the same directed-state traversal. The best energized tile count is the answer; a corner must be tested in each of its two inward-facing directions.

### Expected outcome
The best perimeter entry for that layout energizes 51 tiles.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 51, 1, 3, 5, 1, 11, 12, 17.
  - Case 1: expected 51; actual 51
  - Case 2: expected 1; actual 1
  - Case 3: expected 3; actual 3
  - Case 4: expected 5; actual 5
  - Case 5: expected 1; actual 1
  - Case 6: expected 11; actual 11
  - Case 7: expected 12; actual 12
  - Case 8: expected 17; actual 17
- JavaScript: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 51, 1, 3, 5, 1, 11, 12, 17.
  - Case 1: expected 51; actual 51
  - Case 2: expected 1; actual 1
  - Case 3: expected 3; actual 3
  - Case 4: expected 5; actual 5
  - Case 5: expected 1; actual 1
  - Case 6: expected 11; actual 11
  - Case 7: expected 12; actual 12
  - Case 8: expected 17; actual 17
- C++: sample-tested — 8 reproducible sample/custom case(s) passed; expected output(s): 51, 1, 3, 5, 1, 11, 12, 17.
  - Case 1: expected 51; actual 51
  - Case 2: expected 1; actual 1
  - Case 3: expected 3; actual 3
  - Case 4: expected 5; actual 5
  - Case 5: expected 1; actual 1
  - Case 6: expected 11; actual 11
  - Case 7: expected 12; actual 12
  - Case 8: expected 17; actual 17

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
