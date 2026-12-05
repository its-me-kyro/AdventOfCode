# 2016 Day 1 Part 1: No Time for a Taxicab
# Original story: https://adventofcode.com/2016/day/1
# Problem: Compute final Manhattan distance after turns and moves.
# Approach: Update heading modulo four, then add vector times distance.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
steps = Path("input.txt").read_text().strip().split(", ")
dirs = [(0, 1), (1, 0), (0, -1), (-1, 0)]
d = x = y = 0
for step in steps:
    d = (d + (1 if step[0] == "R" else -1)) % 4
    dist = int(step[1:])
    dx, dy = dirs[d]
    x += dx * dist
    y += dy * dist
print(abs(x) + abs(y))
