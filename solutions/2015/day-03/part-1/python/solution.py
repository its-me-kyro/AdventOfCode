# 2015 Day 3 Part 1: Perfectly Spherical Houses in a Vacuum
# Original story: https://adventofcode.com/2015/day/3
# Problem: Count houses visited by Santa.
# Approach: Walk grid from origin and insert positions in a set.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
moves = Path("input.txt").read_text().strip()
dirs = {"^": (0, 1), "v": (0, -1), ">": (1, 0), "<": (-1, 0)}
x = y = 0
seen = {(0, 0)}
for ch in moves:
    dx, dy = dirs[ch]
    x += dx
    y += dy
    seen.add((x, y))
print(len(seen))
