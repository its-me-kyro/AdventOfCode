# 2018 Day 6 Part 1: Chronal Coordinates
# Original story: https://adventofcode.com/2018/day/6
# Problem: Find largest finite Manhattan Voronoi area.
# Approach: Assign unique nearest point in bounding rectangle; discard owners touching boundary.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import sys
PART = 1
text = Path("input.txt").read_text(encoding="utf-8")
from bisect import bisect_left

points = [tuple(map(int, line.split(','))) for line in text.splitlines() if line.strip()]
xs, ys = zip(*points)
x0, x1, y0, y1 = min(xs), max(xs), min(ys), max(ys)
n = len(points)
if PART == 1:
    areas = [0] * n
    unbounded = set()
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            distances = [abs(x-a) + abs(y-b) for a,b in points]
            distance = min(distances)
            if distances.count(distance) == 1:
                owner = distances.index(distance)
                areas[owner] += 1
                if x in (x0, x1) or y in (y0, y1):
                    unbounded.add(owner)
    print(max((a for i,a in enumerate(areas) if i not in unbounded), default=0))
else:
    threshold = 10000
    if len(sys.argv) > 1:
        if len(sys.argv) != 3 or sys.argv[1] != '--threshold':
            raise ValueError('usage: --threshold value')
        threshold = int(sys.argv[2])
    if threshold < 1:
        print(0)
    else:
        margin = threshold // n + 1
        sums_y = sorted(sum(abs(y-v) for v in ys) for y in range(y0-margin, y1+margin+1))
        print(sum(bisect_left(sums_y, threshold - sum(abs(x-v) for v in xs))
                  for x in range(x0-margin, x1+margin+1)))
