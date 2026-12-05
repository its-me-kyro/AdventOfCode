# 2020 · Day 20: Jurassic Jigsaw

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2020/day/20

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A photograph must be reconstructed from square tiles that can be turned or flipped. After assembling it, look for a shape hidden in the finished image.

## Part 1 — Problem
Multiply corner tile IDs.

### Proposed solution / implementation approach
Canonicalize borders under reversal; corners have two unmatched sides.

Index each tile edge by a canonical representation that treats an edge and its reverse alike. An edge appearing on only one tile is outside the completed puzzle. Find the tiles with two outside edges and multiply their IDs.

### Expected outcome
The custom 2-by-2 tile set has corners 2, 3, 4, and 5. Their product is 120.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 120.
  - Case 1: expected 120; actual 120
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 120.
  - Case 1: expected 120; actual 120
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 120.
  - Case 1: expected 120; actual 120

## Part 2 — Problem
Assemble image and count roughness after monsters.

### Proposed solution / implementation approach
Backtrack tile orientations matching edges, strip borders, scan all image orientations for pattern and subtract covered pixels.

Place tiles row by row, backtracking over rotations and reflections. Each placement must agree with its already placed neighbors and the puzzle boundary. Strip the tile borders, search the assembled image in each orientation, and subtract all marked pixels covered by the pattern from the image total.

### Expected outcome
After border removal, the custom tile fixture is too narrow for the search pattern, so all 119 marked pixels remain.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 119.
  - Case 1: expected 119; actual 119
- JavaScript: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 119.
  - Case 1: expected 119; actual 119
- C++: sample-tested — 1 reproducible sample/custom case(s) passed; expected output(s): 119.
  - Case 1: expected 119; actual 119

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
