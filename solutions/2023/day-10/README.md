# 2023 · Day 10: Pipe Maze

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2023/day/10

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
An underground pipe drawing mixes a connected animal trail with spare pieces. You begin at the sole start marker and reconstruct the actual loop.

## Part 1 — Problem
Find maximum distance on closed pipe loop.

### Proposed solution / implementation approach
Determine start connections and trace loop; distance is half loop length.

Find the two neighbors whose pipes connect back to the start, which also tells you the two openings of the start tile. Walk the loop by taking the opening other than the one you entered through. The two routes from the start meet halfway around, so the maximum shortest-path distance is half the loop length.

### Expected outcome
The small public loop has eight boundary tiles, and its farthest tile is four steps away.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 4, 8, 8, 7, 2.
  - Case 1: expected 4; actual 4
  - Case 2: expected 8; actual 8
  - Case 3: expected 8; actual 8
  - Case 4: expected 7; actual 7
  - Case 5: expected 2; actual 2
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 4, 8, 8, 7, 2.
  - Case 1: expected 4; actual 4
  - Case 2: expected 8; actual 8
  - Case 3: expected 8; actual 8
  - Case 4: expected 7; actual 7
  - Case 5: expected 2; actual 2
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 4, 8, 8, 7, 2.
  - Case 1: expected 4; actual 4
  - Case 2: expected 8; actual 8
  - Case 3: expected 8; actual 8
  - Case 4: expected 7; actual 7
  - Case 5: expected 2; actual 2

## Part 2 — Problem
Count enclosed grid tiles.

### Proposed solution / implementation approach
Use shoelace/Pick theorem on loop centers or flood-fill an expanded grid.

Treat the centers of the loop tiles as the vertices of a simple lattice polygon. The shoelace sum gives twice its area. Because the loop uses one-cell edges, its number of boundary lattice points is its length. Pick’s theorem yields the number of strictly interior tiles, regardless of any disconnected pipes occupying those tiles.

### Expected outcome
The public example with a loop bending inward encloses four tiles. A synthetic rectangular loop also counts disconnected junk inside it as ordinary interior tiles.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 1, 4, 8, 6, 0.
  - Case 1: expected 1; actual 1
  - Case 2: expected 4; actual 4
  - Case 3: expected 8; actual 8
  - Case 4: expected 6; actual 6
  - Case 5: expected 0; actual 0
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 1, 4, 8, 6, 0.
  - Case 1: expected 1; actual 1
  - Case 2: expected 4; actual 4
  - Case 3: expected 8; actual 8
  - Case 4: expected 6; actual 6
  - Case 5: expected 0; actual 0
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): 1, 4, 8, 6, 0.
  - Case 1: expected 1; actual 1
  - Case 2: expected 4; actual 4
  - Case 3: expected 8; actual 8
  - Case 4: expected 6; actual 6
  - Case 5: expected 0; actual 0

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
