# 2021 · Day 13: Transparent Origami

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2021/day/13

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
The code needed to operate the submarine’s thermal camera is hidden among dots on a folding sheet.

## Part 1 — Problem
Count dots after first fold.

### Proposed solution / implementation approach
Reflect points beyond fold coordinate and deduplicate.

Keep dots in a set. For the first fold, mirror coordinates beyond the fold line across it, leaving the near side fixed. When two dots land on the same coordinates the set stores only one.

### Expected outcome
The published dot arrangement leaves 17 visible dots after the first fold.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 17, 3.
  - Case 1: expected 17; actual 17
  - Case 2: expected 3; actual 3
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 17, 3.
  - Case 1: expected 17; actual 17
  - Case 2: expected 3; actual 3
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 17, 3.
  - Case 1: expected 17; actual 17
  - Case 2: expected 3; actual 3

## Part 2 — Problem
Read final code.

### Proposed solution / implementation approach
Apply remaining folds and render set of points.

Apply every fold and render the tight bounding rectangle. On a six-row display, split on fully blank separator columns and compare each glyph with the credited bitmap table. Return an exact raster if the pattern is not recognized or if --raster is requested.

### Expected outcome
The published sample produces a five-by-five outline, so the exact raster is returned. A separate folding fixture decodes all 18 supported six-row glyphs.

### Source code
- [Python](part-2/python/solution.py) — third-party data from Benjamin Soyka (MIT); https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a @ a64eb666f9ebdb2235533d96e65f77b07406775a; license notice in source; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — third-party data from Benjamin Soyka (MIT); https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a @ a64eb666f9ebdb2235533d96e65f77b07406775a; license notice in source; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — third-party data from Benjamin Soyka (MIT); https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a @ a64eb666f9ebdb2235533d96e65f77b07406775a; license notice in source; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): #####
#...#
#...#
#...#
#####, IYZAJCBEFGHKLOPRSU, ###
.#.
.#.
.#.
.#.
###, #.#.#, #.
..
..
.#
..
#..
  - Case 1: expected #####
#...#
#...#
#...#
#####; actual #####
#...#
#...#
#...#
#####
  - Case 2: expected IYZAJCBEFGHKLOPRSU; actual IYZAJCBEFGHKLOPRSU
  - Case 3: expected ###
.#.
.#.
.#.
.#.
###; actual ###
.#.
.#.
.#.
.#.
###; arguments: --raster
  - Case 4: expected #.#.#; actual #.#.#
  - Case 5: expected #.
..
..
.#
..
#.; actual #.
..
..
.#
..
#.
- JavaScript: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): #####
#...#
#...#
#...#
#####, IYZAJCBEFGHKLOPRSU, ###
.#.
.#.
.#.
.#.
###, #.#.#, #.
..
..
.#
..
#..
  - Case 1: expected #####
#...#
#...#
#...#
#####; actual #####
#...#
#...#
#...#
#####
  - Case 2: expected IYZAJCBEFGHKLOPRSU; actual IYZAJCBEFGHKLOPRSU
  - Case 3: expected ###
.#.
.#.
.#.
.#.
###; actual ###
.#.
.#.
.#.
.#.
###; arguments: --raster
  - Case 4: expected #.#.#; actual #.#.#
  - Case 5: expected #.
..
..
.#
..
#.; actual #.
..
..
.#
..
#.
- C++: sample-tested — 5 reproducible sample/custom case(s) passed; expected output(s): #####
#...#
#...#
#...#
#####, IYZAJCBEFGHKLOPRSU, ###
.#.
.#.
.#.
.#.
###, #.#.#, #.
..
..
.#
..
#..
  - Case 1: expected #####
#...#
#...#
#...#
#####; actual #####
#...#
#...#
#...#
#####
  - Case 2: expected IYZAJCBEFGHKLOPRSU; actual IYZAJCBEFGHKLOPRSU
  - Case 3: expected ###
.#.
.#.
.#.
.#.
###; actual ###
.#.
.#.
.#.
.#.
###; arguments: --raster
  - Case 4: expected #.#.#; actual #.#.#
  - Case 5: expected #.
..
..
.#
..
#.; actual #.
..
..
.#
..
#.

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
