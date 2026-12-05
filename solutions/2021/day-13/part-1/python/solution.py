# 2021 Day 13 Part 1: Transparent Origami
# Original story: https://adventofcode.com/2021/day/13
# Problem: Count dots after first fold.
# Approach: Reflect points beyond fold coordinate and deduplicate.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

import argparse
import re
from pathlib import Path

PART = 1
GLYPHS = {}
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
