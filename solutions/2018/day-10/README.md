# 2018 · Day 10: The Stars Align

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2018/day/10

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
Lost in a past era, the traveler looks up at a rescue signal. Separate lights drift across the sky and briefly line up to spell a message.

## Part 1 — Problem
Find readable message of moving points.

### Proposed solution / implementation approach
Evaluate bounding box area across time, locate minimum and render points.

Find the tightest display using the same time calculation as Part 2. Render every light into its exact grid cell, split the image at entirely blank columns, and match each group to a letter's bitmap. The default reads the 10-row puzzle font and the 8-row sample letters; --raster prints the image itself if an unfamiliar font needs inspection.

### Expected outcome
The official moving lights spell HI. A synthetic 10-row display independently exercises all 15 supported tall glyphs.

### Source code
- [Python](part-1/python/solution.py) — third-party data from Justin Le (mstksg) (BSD-3-Clause); https://github.com/mstksg/advent-of-code-ocr/tree/e6bd7d3f02a6c7497c4947107effda93d9fd051b @ e6bd7d3f02a6c7497c4947107effda93d9fd051b; license notice in source; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — third-party data from Justin Le (mstksg) (BSD-3-Clause); https://github.com/mstksg/advent-of-code-ocr/tree/e6bd7d3f02a6c7497c4947107effda93d9fd051b @ e6bd7d3f02a6c7497c4947107effda93d9fd051b; license notice in source; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — third-party data from Justin Le (mstksg) (BSD-3-Clause); https://github.com/mstksg/advent-of-code-ocr/tree/e6bd7d3f02a6c7497c4947107effda93d9fd051b @ e6bd7d3f02a6c7497c4947107effda93d9fd051b; license notice in source; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): HI, ABCEFGHJKLNPRXZ, #..
..#.
  - Case 1: expected HI; actual HI
  - Case 2: expected ABCEFGHJKLNPRXZ; actual ABCEFGHJKLNPRXZ
  - Case 3: expected #..
..#; actual #..
..#; arguments: --raster
- JavaScript: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): HI, ABCEFGHJKLNPRXZ, #..
..#.
  - Case 1: expected HI; actual HI
  - Case 2: expected ABCEFGHJKLNPRXZ; actual ABCEFGHJKLNPRXZ
  - Case 3: expected #..
..#; actual #..
..#; arguments: --raster
- C++: sample-tested — 3 reproducible sample/custom case(s) passed; expected output(s): HI, ABCEFGHJKLNPRXZ, #..
..#.
  - Case 1: expected HI; actual HI
  - Case 2: expected ABCEFGHJKLNPRXZ; actual ABCEFGHJKLNPRXZ
  - Case 3: expected #..
..#; actual #..
..#; arguments: --raster

## Part 2 — Problem
Report time of alignment.

### Proposed solution / implementation approach
Return time associated with readable minimum.

Each coordinate follows an affine line. Build four integer-time envelopes for the top, bottom, left, and right edges. Between consecutive envelope changes, width and height are affine, so their product is quadratic. Compare endpoints and the integer neighbors of each relevant vertex; once the final envelopes take over, neither dimension decreases. Break area ties toward the earlier second.

### Expected outcome
The sample aligns at second 3. A synthetic message whose top and bottom points separate in either time direction aligns at second 1234.

### Source code
- [Python](part-2/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 3, 1234, 0, 14.
  - Case 1: expected 3; actual 3
  - Case 2: expected 1234; actual 1234
  - Case 3: expected 0; actual 0
  - Case 4: expected 14; actual 14
- JavaScript: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 3, 1234, 0, 14.
  - Case 1: expected 3; actual 3
  - Case 2: expected 1234; actual 1234
  - Case 3: expected 0; actual 0
  - Case 4: expected 14; actual 14
- C++: sample-tested — 4 reproducible sample/custom case(s) passed; expected output(s): 3, 1234, 0, 14.
  - Case 1: expected 3; actual 3
  - Case 2: expected 1234; actual 1234
  - Case 3: expected 0; actual 0
  - Case 4: expected 14; actual 14

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
