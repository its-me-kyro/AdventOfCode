# 2016 Day 1 Part 2: No Time for a Taxicab
# Original story: https://adventofcode.com/2016/day/1
# Problem: Find first revisited block.
# Approach: Walk one unit at a time and stop on first repeated coordinate.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
steps = Path("input.txt").read_text().strip().split(", ")
dirs = [(0, 1), (1, 0), (0, -1), (-1, 0)]
d = x = y = 0
seen = {(0, 0)}
for step in steps:
    d = (d + (1 if step[0] == "R" else -1)) % 4
    dx, dy = dirs[d]
    for _ in range(int(step[1:])):
        x += dx
        y += dy
        if (x, y) in seen:
            print(abs(x) + abs(y))
            raise SystemExit
        seen.add((x, y))
