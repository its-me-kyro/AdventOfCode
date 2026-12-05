# 2022 Day 10 Part 2: Cathode-Ray Tube
# Original story: https://adventofcode.com/2022/day/10
# Problem: Draw CRT display.
# Approach: For each cycle light pixel when column is within one of X; render 40-wide rows.
# Provenance: third-party data from Benjamin Soyka (MIT); https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a @ a64eb666f9ebdb2235533d96e65f77b07406775a; license notice in source
# Version: 26.5.1

# Glyph data only: Benjamin Soyka, advent-of-code-ocr
# https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a
# MIT License
#
# Copyright (c) 2020, 2025 Benjamin Soyka
#
# Permission is hereby granted, free of charge, to any person obtaining a copy of
# this software and associated documentation files (the "Software"), to deal in
# the Software without restriction, including without limitation the rights to
# use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
# the Software, and to permit persons to whom the Software is furnished to do so,
# subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
# FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
# COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
# IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
# CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

import sys
from pathlib import Path

PART = 2
GLYPHS = {'.##.\n#..#\n#..#\n####\n#..#\n#..#': 'A', '###.\n#..#\n###.\n#..#\n#..#\n###.': 'B', '.##.\n#..#\n#...\n#...\n#..#\n.##.': 'C', '####\n#...\n###.\n#...\n#...\n####': 'E', '####\n#...\n###.\n#...\n#...\n#...': 'F', '.##.\n#..#\n#...\n#.##\n#..#\n.###': 'G', '#..#\n#..#\n####\n#..#\n#..#\n#..#': 'H', '###\n.#.\n.#.\n.#.\n.#.\n###': 'I', '..##\n...#\n...#\n...#\n#..#\n.##.': 'J', '#..#\n#.#.\n##..\n#.#.\n#.#.\n#..#': 'K', '#...\n#...\n#...\n#...\n#...\n####': 'L', '.##.\n#..#\n#..#\n#..#\n#..#\n.##.': 'O', '###.\n#..#\n#..#\n###.\n#...\n#...': 'P', '###.\n#..#\n#..#\n###.\n#.#.\n#..#': 'R', '.###\n#...\n#...\n.##.\n...#\n###.': 'S', '#..#\n#..#\n#..#\n#..#\n#..#\n.##.': 'U', '#...\n#...\n.#.#\n..#.\n..#.\n..#.': 'Y', '####\n...#\n..#.\n.#..\n#...\n####': 'Z'}
x = 1
signal = 0
cycle = 0
dots = []
for line in Path("input.txt").read_text().splitlines():
    fields = line.split()
    if fields == ["noop"]:
        ticks, increment = 1, 0
    elif len(fields) == 2 and fields[0] == "addx":
        ticks, increment = 2, int(fields[1])
    else:
        raise ValueError(f"invalid instruction: {line}")
    for _ in range(ticks):
        if PART == 2 and cycle < 240:
            dots.append("#" if abs(cycle % 40 - x) <= 1 else ".")
        cycle += 1
        if cycle <= 220 and cycle % 40 == 20:
            signal += cycle * x
    x += increment
if PART == 1:
    print(signal)
else:
    rows = ["".join(dots[i:i + 40]) for i in range(0, len(dots), 40)]
    letters = []
    if len(dots) == 240 and "--raster" not in sys.argv[1:]:
        left = None
        for col in range(41):
            lit = col < 40 and any(row[col] == "#" for row in rows)
            if lit and left is None:
                left = col
            if not lit and left is not None:
                letter = GLYPHS.get("\n".join(row[left:col] for row in rows))
                if letter is None:
                    letters.clear()
                    break
                letters.append(letter)
                left = None
    print("".join(letters) if letters else "\n".join(rows))
