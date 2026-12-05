# 2019 · Day 08: Space Image Format

Release: 26.5.1

## Original story and official problem
https://adventofcode.com/2019/day/8

Read the original story on Advent of Code. The summaries below are independently written study notes, not official puzzle text or answers.

## Story / challenge overview
A transmitted image stores layers rather than flat pixels. Use the layer data to check its integrity before reading the final image.

## Part 1 — Problem
Compute checksum of layer with fewest zeros.

### Proposed solution / implementation approach
Split layers of 25x6, multiply ones and twos in minimum-zero layer.

Split input digits into layers with width times height pixels. Pick the layer with the fewest zeros and multiply its counts of ones and twos. The default image size is 25 by 6; CLI dimensions permit small reproductions.

### Expected outcome
The published 3-by-2 stream 123456789012 has checksum 1.

### Source code
- [Python](part-1/python/solution.py) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-1/javascript/solution.js) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-1/cpp/solution.cpp) — New AI-authored implementation; see validation notes; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1, 5625.
  - Case 1: expected 1; actual 1; arguments: --width 3 --height 2
  - Case 2: expected 5625; actual 5625
- JavaScript: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1, 5625.
  - Case 1: expected 1; actual 1; arguments: --width 3 --height 2
  - Case 2: expected 5625; actual 5625
- C++: sample-tested — 2 reproducible sample/custom case(s) passed; expected output(s): 1, 5625.
  - Case 1: expected 1; actual 1; arguments: --width 3 --height 2
  - Case 2: expected 5625; actual 5625

## Part 2 — Problem
Decode image.

### Proposed solution / implementation approach
For each pixel take first nontransparent layer value, then render.

At each pixel, find the first nontransparent value in the ordered layers. Recognize the known 4-by-6 glyphs in five-column slots, including their spacer. With an unknown glyph or format, or if requested using --raster, output the exact composed on/off image.

### Expected outcome
A custom transparent first layer hiding five 4-by-6 glyphs decodes to ACERZ at the default dimensions.

### Source code
- [Python](part-2/python/solution.py) — third-party data from Benjamin Soyka (MIT); https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a @ a64eb666f9ebdb2235533d96e65f77b07406775a; license notice in source; Archive credit: Christmas Code Express Core (initial archive)
- [JavaScript](part-2/javascript/solution.js) — third-party data from Benjamin Soyka (MIT); https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a @ a64eb666f9ebdb2235533d96e65f77b07406775a; license notice in source; Archive credit: Christmas Code Express Core (initial archive)
- [C++](part-2/cpp/solution.cpp) — third-party data from Benjamin Soyka (MIT); https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a @ a64eb666f9ebdb2235533d96e65f77b07406775a; license notice in source; Archive credit: Christmas Code Express Core (initial archive)

### Runtime verification
- Python: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): .#
#., #.
.#, ACERZ, .##...##..####.###..####.
#..#.#..#.#....#..#....#.
#..#.#....###..#..#...#..
####.#....#....###...#...
#..#.#..#.#....#.#..#....
#..#..##..####.#..#.####., ABCEFGHIJKLOPRSUYZ, .##..###...##..####.####..##..#..#..###...##.#..#.#.....##..###..###...###.#..#.#....####.
#..#.#..#.#..#.#....#....#..#.#..#...#.....#.#.#..#....#..#.#..#.#..#.#....#..#.#.......#.
#..#.###..#....###..###..#....####...#.....#.##...#....#..#.#..#.#..#.#....#..#..#.#...#..
####.#..#.#....#....#....#.##.#..#...#.....#.#.#..#....#..#.###..###...##..#..#...#...#...
#..#.#..#.#..#.#....#....#..#.#..#...#..#..#.#.#..#....#..#.#....#.#.....#.#..#...#..#....
#..#.###...##..####.#.....###.#..#..###..##..#..#.####..##..#....#..#.###...##....#..####..
  - Case 1: expected .#
#.; actual .#
#.; arguments: --width 2 --height 2
  - Case 2: expected #.
.#; actual #.
.#; arguments: --width 2 --height 2 --raster
  - Case 3: expected ACERZ; actual ACERZ
  - Case 4: expected .##...##..####.###..####.
#..#.#..#.#....#..#....#.
#..#.#....###..#..#...#..
####.#....#....###...#...
#..#.#..#.#....#.#..#....
#..#..##..####.#..#.####.; actual .##...##..####.###..####.
#..#.#..#.#....#..#....#.
#..#.#....###..#..#...#..
####.#....#....###...#...
#..#.#..#.#....#.#..#....
#..#..##..####.#..#.####.; arguments: --raster
  - Case 5: expected ABCEFGHIJKLOPRSUYZ; actual ABCEFGHIJKLOPRSUYZ; arguments: --width 90
  - Case 6: expected .##..###...##..####.####..##..#..#..###...##.#..#.#.....##..###..###...###.#..#.#....####.
#..#.#..#.#..#.#....#....#..#.#..#...#.....#.#.#..#....#..#.#..#.#..#.#....#..#.#.......#.
#..#.###..#....###..###..#....####...#.....#.##...#....#..#.#..#.#..#.#....#..#..#.#...#..
####.#..#.#....#....#....#.##.#..#...#.....#.#.#..#....#..#.###..###...##..#..#...#...#...
#..#.#..#.#..#.#....#....#..#.#..#...#..#..#.#.#..#....#..#.#....#.#.....#.#..#...#..#....
#..#.###...##..####.#.....###.#..#..###..##..#..#.####..##..#....#..#.###...##....#..####.; actual .##..###...##..####.####..##..#..#..###...##.#..#.#.....##..###..###...###.#..#.#....####.
#..#.#..#.#..#.#....#....#..#.#..#...#.....#.#.#..#....#..#.#..#.#..#.#....#..#.#.......#.
#..#.###..#....###..###..#....####...#.....#.##...#....#..#.#..#.#..#.#....#..#..#.#...#..
####.#..#.#....#....#....#.##.#..#...#.....#.#.#..#....#..#.###..###...##..#..#...#...#...
#..#.#..#.#..#.#....#....#..#.#..#...#..#..#.#.#..#....#..#.#....#.#.....#.#..#...#..#....
#..#.###...##..####.#.....###.#..#..###..##..#..#.####..##..#....#..#.###...##....#..####.; arguments: --width 90 --raster
- JavaScript: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): .#
#., #.
.#, ACERZ, .##...##..####.###..####.
#..#.#..#.#....#..#....#.
#..#.#....###..#..#...#..
####.#....#....###...#...
#..#.#..#.#....#.#..#....
#..#..##..####.#..#.####., ABCEFGHIJKLOPRSUYZ, .##..###...##..####.####..##..#..#..###...##.#..#.#.....##..###..###...###.#..#.#....####.
#..#.#..#.#..#.#....#....#..#.#..#...#.....#.#.#..#....#..#.#..#.#..#.#....#..#.#.......#.
#..#.###..#....###..###..#....####...#.....#.##...#....#..#.#..#.#..#.#....#..#..#.#...#..
####.#..#.#....#....#....#.##.#..#...#.....#.#.#..#....#..#.###..###...##..#..#...#...#...
#..#.#..#.#..#.#....#....#..#.#..#...#..#..#.#.#..#....#..#.#....#.#.....#.#..#...#..#....
#..#.###...##..####.#.....###.#..#..###..##..#..#.####..##..#....#..#.###...##....#..####..
  - Case 1: expected .#
#.; actual .#
#.; arguments: --width 2 --height 2
  - Case 2: expected #.
.#; actual #.
.#; arguments: --width 2 --height 2 --raster
  - Case 3: expected ACERZ; actual ACERZ
  - Case 4: expected .##...##..####.###..####.
#..#.#..#.#....#..#....#.
#..#.#....###..#..#...#..
####.#....#....###...#...
#..#.#..#.#....#.#..#....
#..#..##..####.#..#.####.; actual .##...##..####.###..####.
#..#.#..#.#....#..#....#.
#..#.#....###..#..#...#..
####.#....#....###...#...
#..#.#..#.#....#.#..#....
#..#..##..####.#..#.####.; arguments: --raster
  - Case 5: expected ABCEFGHIJKLOPRSUYZ; actual ABCEFGHIJKLOPRSUYZ; arguments: --width 90
  - Case 6: expected .##..###...##..####.####..##..#..#..###...##.#..#.#.....##..###..###...###.#..#.#....####.
#..#.#..#.#..#.#....#....#..#.#..#...#.....#.#.#..#....#..#.#..#.#..#.#....#..#.#.......#.
#..#.###..#....###..###..#....####...#.....#.##...#....#..#.#..#.#..#.#....#..#..#.#...#..
####.#..#.#....#....#....#.##.#..#...#.....#.#.#..#....#..#.###..###...##..#..#...#...#...
#..#.#..#.#..#.#....#....#..#.#..#...#..#..#.#.#..#....#..#.#....#.#.....#.#..#...#..#....
#..#.###...##..####.#.....###.#..#..###..##..#..#.####..##..#....#..#.###...##....#..####.; actual .##..###...##..####.####..##..#..#..###...##.#..#.#.....##..###..###...###.#..#.#....####.
#..#.#..#.#..#.#....#....#..#.#..#...#.....#.#.#..#....#..#.#..#.#..#.#....#..#.#.......#.
#..#.###..#....###..###..#....####...#.....#.##...#....#..#.#..#.#..#.#....#..#..#.#...#..
####.#..#.#....#....#....#.##.#..#...#.....#.#.#..#....#..#.###..###...##..#..#...#...#...
#..#.#..#.#..#.#....#....#..#.#..#...#..#..#.#.#..#....#..#.#....#.#.....#.#..#...#..#....
#..#.###...##..####.#.....###.#..#..###..##..#..#.####..##..#....#..#.###...##....#..####.; arguments: --width 90 --raster
- C++: sample-tested — 6 reproducible sample/custom case(s) passed; expected output(s): .#
#., #.
.#, ACERZ, .##...##..####.###..####.
#..#.#..#.#....#..#....#.
#..#.#....###..#..#...#..
####.#....#....###...#...
#..#.#..#.#....#.#..#....
#..#..##..####.#..#.####., ABCEFGHIJKLOPRSUYZ, .##..###...##..####.####..##..#..#..###...##.#..#.#.....##..###..###...###.#..#.#....####.
#..#.#..#.#..#.#....#....#..#.#..#...#.....#.#.#..#....#..#.#..#.#..#.#....#..#.#.......#.
#..#.###..#....###..###..#....####...#.....#.##...#....#..#.#..#.#..#.#....#..#..#.#...#..
####.#..#.#....#....#....#.##.#..#...#.....#.#.#..#....#..#.###..###...##..#..#...#...#...
#..#.#..#.#..#.#....#....#..#.#..#...#..#..#.#.#..#....#..#.#....#.#.....#.#..#...#..#....
#..#.###...##..####.#.....###.#..#..###..##..#..#.####..##..#....#..#.###...##....#..####..
  - Case 1: expected .#
#.; actual .#
#.; arguments: --width 2 --height 2
  - Case 2: expected #.
.#; actual #.
.#; arguments: --width 2 --height 2 --raster
  - Case 3: expected ACERZ; actual ACERZ
  - Case 4: expected .##...##..####.###..####.
#..#.#..#.#....#..#....#.
#..#.#....###..#..#...#..
####.#....#....###...#...
#..#.#..#.#....#.#..#....
#..#..##..####.#..#.####.; actual .##...##..####.###..####.
#..#.#..#.#....#..#....#.
#..#.#....###..#..#...#..
####.#....#....###...#...
#..#.#..#.#....#.#..#....
#..#..##..####.#..#.####.; arguments: --raster
  - Case 5: expected ABCEFGHIJKLOPRSUYZ; actual ABCEFGHIJKLOPRSUYZ; arguments: --width 90
  - Case 6: expected .##..###...##..####.####..##..#..#..###...##.#..#.#.....##..###..###...###.#..#.#....####.
#..#.#..#.#..#.#....#....#..#.#..#...#.....#.#.#..#....#..#.#..#.#..#.#....#..#.#.......#.
#..#.###..#....###..###..#....####...#.....#.##...#....#..#.#..#.#..#.#....#..#..#.#...#..
####.#..#.#....#....#....#.##.#..#...#.....#.#.#..#....#..#.###..###...##..#..#...#...#...
#..#.#..#.#..#.#....#....#..#.#..#...#..#..#.#.#..#....#..#.#....#.#.....#.#..#...#..#....
#..#.###...##..####.#.....###.#..#..###..##..#..#.####..##..#....#..#.###...##....#..####.; actual .##..###...##..####.####..##..#..#..###...##.#..#.#.....##..###..###...###.#..#.#....####.
#..#.#..#.#..#.#....#....#..#.#..#...#.....#.#.#..#....#..#.#..#.#..#.#....#..#.#.......#.
#..#.###..#....###..###..#....####...#.....#.##...#....#..#.#..#.#..#.#....#..#..#.#...#..
####.#..#.#....#....#....#.##.#..#...#.....#.#.#..#....#..#.###..###...##..#..#...#...#...
#..#.#..#.#..#.#....#....#..#.#..#...#..#..#.#.#..#....#..#.#....#.#.....#.#..#...#..#....
#..#.###...##..####.#.....###.#..#..###..##..#..#.####..##..#....#..#.###...##....#..####.; arguments: --width 90 --raster

## Local input
Save your own input as `input.txt` beside your chosen solution. Do not publish personal puzzle inputs. Run from that folder. JavaScript uses CommonJS; use Node.js.
