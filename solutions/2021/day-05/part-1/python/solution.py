# 2021 Day 5 Part 1: Hydrothermal Venture
# Original story: https://adventofcode.com/2021/day/5
# Problem: Count overlaps of horizontal/vertical segments.
# Approach: Enumerate inclusive integer points and count frequency.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
from collections import Counter
from pathlib import Path
import re

points = Counter()
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    m = re.fullmatch(r"\s*(-?\d+),(-?\d+)\s*->\s*(-?\d+),(-?\d+)\s*", line)
    if not m:
        raise ValueError("Malformed segment")
    x, y, a, b = map(int, m.groups())
    dx, dy = a-x, b-y
    if dx and dy:
        if PART == 1:
            continue
        if abs(dx) != abs(dy):
            raise ValueError("Expected horizontal, vertical or 45-degree segment")
    sx, sy = (dx > 0)-(dx < 0), (dy > 0)-(dy < 0)
    for k in range(max(abs(dx), abs(dy))+1):
        points[x+k*sx, y+k*sy] += 1
print(sum(v >= 2 for v in points.values()))
