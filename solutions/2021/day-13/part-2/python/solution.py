# 2021 Day 13 Part 2: Transparent Origami
# Original story: https://adventofcode.com/2021/day/13
# Problem: Read final code.
# Approach: Apply remaining folds and render set of points.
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
import argparse
import re
from pathlib import Path

PART = 2
GLYPHS = {'.##.\n#..#\n#..#\n####\n#..#\n#..#': 'A', '###.\n#..#\n###.\n#..#\n#..#\n###.': 'B', '.##.\n#..#\n#...\n#...\n#..#\n.##.': 'C', '####\n#...\n###.\n#...\n#...\n####': 'E', '####\n#...\n###.\n#...\n#...\n#...': 'F', '.##.\n#..#\n#...\n#.##\n#..#\n.###': 'G', '#..#\n#..#\n####\n#..#\n#..#\n#..#': 'H', '###\n.#.\n.#.\n.#.\n.#.\n###': 'I', '..##\n...#\n...#\n...#\n#..#\n.##.': 'J', '#..#\n#.#.\n##..\n#.#.\n#.#.\n#..#': 'K', '#...\n#...\n#...\n#...\n#...\n####': 'L', '.##.\n#..#\n#..#\n#..#\n#..#\n.##.': 'O', '###.\n#..#\n#..#\n###.\n#...\n#...': 'P', '###.\n#..#\n#..#\n###.\n#.#.\n#..#': 'R', '.###\n#...\n#...\n.##.\n...#\n###.': 'S', '#..#\n#..#\n#..#\n#..#\n#..#\n.##.': 'U', '#...\n#...\n.#.#\n..#.\n..#.\n..#.': 'Y', '####\n...#\n..#.\n.#..\n#...\n####': 'Z'}
p = argparse.ArgumentParser()
p.add_argument('--raster', action='store_true')
args = p.parse_args()
points, folds = set(), []
for line in Path('input.txt').read_text().splitlines():
    s = line.strip()
    if not s:
        continue
    if m := re.fullmatch(r'(\d+),(\d+)',s):
        points.add(tuple(map(int,m.groups())))
    elif m := re.fullmatch(r'fold along ([xy])=(\d+)',s):
        folds.append((m[1],int(m[2])))
    else:
        raise ValueError('Invalid point or fold')
for axis,k in (folds[:1] if PART == 1 else folds):
    if axis == 'x':
        points = {(x if x <= k else k - (x - k),y) for x,y in points}
    else:
        points = {(x,y if y <= k else k - (y - k)) for x,y in points}
if PART == 1:
    print(len(points))
else:
    if not points:
        print('')
        raise SystemExit
    xs,ys = zip(*points)
    x0,x1,y0,y1 = min(xs),max(xs),min(ys),max(ys)
    rows = [''.join('#' if (x,y) in points else '.' for x in range(x0,x1+1)) for y in range(y0,y1+1)]
    letters = []
    block = None
    if len(rows) == 6 and not args.raster:
        for x in range(len(rows[0])+1):
            if x < len(rows[0]) and any(row[x]=='#' for row in rows):
                if block is None:
                    block = x
            elif block is not None:
                letter = GLYPHS.get('\n'.join(row[block:x] for row in rows))
                if not letter:
                    letters.clear()
                    break
                letters.append(letter)
                block = None
    print(''.join(letters) or '\n'.join(rows))
