# 2022 · Day 22: Monkey Map

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2022/day/22

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A trail is drawn on an unusual map with blank space and walls. The same route can be read on a flat wrapping board or on the surface of a folded cube.

## Part 1 — Problem
Compute final password walking flat map.

### Proposed solution / implementation approach
Parse turns/steps, wrap across nonvoid row/column extents, stop at walls.

Start at the leftmost open tile of the top map row. Apply each turn or forward step in order. On stepping off the map, wrap along the same row or column to the next tile; if that tile is a wall, reject the step. Encode the final one-based row, column, and direction.

### Expected outcome
The published flat-map walk produces password 6032.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 6032, 1008, 1008, 1008, 1012, 1012.
  - Case 1: expected 6032; actual 6032
  - Case 2: expected 1008; actual 1008
  - Case 3: expected 1008; actual 1008
  - Case 4: expected 1008; actual 1008
  - Case 5: expected 1012; actual 1012
  - Case 6: expected 1012; actual 1012
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 6032, 1008, 1008, 1008, 1012, 1012.
  - Case 1: expected 6032; actual 6032
  - Case 2: expected 1008; actual 1008
  - Case 3: expected 1008; actual 1008
  - Case 4: expected 1008; actual 1008
  - Case 5: expected 1012; actual 1012
  - Case 6: expected 1012; actual 1012
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 6032, 1008, 1008, 1008, 1012, 1012.
  - Case 1: expected 6032; actual 6032
  - Case 2: expected 1008; actual 1008
  - Case 3: expected 1008; actual 1008
  - Case 4: expected 1008; actual 1008
  - Case 5: expected 1012; actual 1012
  - Case 6: expected 1012; actual 1012

## Part 2 — Problem
Walk folded cube.

### Proposed solution / implementation approach
Infer face size/net orientations in 3D; map edge coordinates and headings to adjacent face, then simulate.

Infer the side length from the map area, identify the six square faces, and propagate three-dimensional right, down, and outward axes across adjacent faces. To cross a missing edge, select the face whose normal matches the old movement direction. The new heading is the negative of the old face normal; compare the two edge axes to preserve or reverse the offset. If the destination is a wall, neither position nor facing changes.

### Expected outcome
Folding the same six-face net produces password 5031. A smaller reversed-seam fixture produces 3025.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 5031, 1008, 2013, 1008, 3025, 1012.
  - Case 1: expected 5031; actual 5031
  - Case 2: expected 1008; actual 1008
  - Case 3: expected 2013; actual 2013
  - Case 4: expected 1008; actual 1008
  - Case 5: expected 3025; actual 3025
  - Case 6: expected 1012; actual 1012
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 5031, 1008, 2013, 1008, 3025, 1012.
  - Case 1: expected 5031; actual 5031
  - Case 2: expected 1008; actual 1008
  - Case 3: expected 2013; actual 2013
  - Case 4: expected 1008; actual 1008
  - Case 5: expected 3025; actual 3025
  - Case 6: expected 1012; actual 1012
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): 5031, 1008, 2013, 1008, 3025, 1012.
  - Case 1: expected 5031; actual 5031
  - Case 2: expected 1008; actual 1008
  - Case 3: expected 2013; actual 2013
  - Case 4: expected 1008; actual 1008
  - Case 5: expected 3025; actual 3025
  - Case 6: expected 1012; actual 1012

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
