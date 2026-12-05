# 2015 Day 2 Part 1: I Was Told There Would Be No Math
# Original story: https://adventofcode.com/2015/day/2
# Problem: Calculate wrapping paper for boxes.
# Approach: Sum 2(lw+wh+hl) plus smallest face area.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
total = 0
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    l, w, h = sorted(int(x) for x in line.split("x"))
    total += 2 * (l * w + w * h + h * l) + l * w
print(total)
