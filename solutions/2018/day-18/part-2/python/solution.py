# 2018 Day 18 Part 2: Settlers of The North Pole
# Original story: https://adventofcode.com/2018/day/18
# Problem: Find value after one billion minutes.
# Approach: Detect repeated entire grid, jump by cycle length.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2

from pathlib import Path
grid = tuple(Path("input.txt").read_text().splitlines())
if not grid or any(len(row) != len(grid[0]) for row in grid):
    raise ValueError("Nonrectangular acre grid")
height, width = len(grid), len(grid[0])

def turn(state):
    rows = []
    for y, row in enumerate(state):
        out = []
        for x, c in enumerate(row):
            neighbors = [state[b][a] for b in range(max(0,y-1),min(height,y+2))
                         for a in range(max(0,x-1),min(width,x+2)) if (b,a)!=(y,x)]
            trees, yards = neighbors.count("|"), neighbors.count("#")
            out.append(("|" if trees>=3 else ".") if c=="." else
                       ("#" if yards>=3 else "|") if c=="|" else
                       ("#" if trees and yards else "."))
        rows.append("".join(out))
    return tuple(rows)

seen = {}
minute, limit = 0, 10 if PART==1 else 1_000_000_000
while minute < limit:
    if grid in seen:
        cycle = minute - seen[grid]
        skip = (limit-minute)//cycle
        if skip:
            minute += skip*cycle
            continue
    seen[grid] = minute
    grid = turn(grid)
    minute += 1
print(sum(r.count("|") for r in grid) * sum(r.count("#") for r in grid))
