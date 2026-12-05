# 2021 Day 9 Part 2: Smoke Basin
# Original story: https://adventofcode.com/2021/day/9
# Problem: Multiply three largest basin sizes.
# Approach: Flood-fill connected non-nine cells under puzzle basin assumptions.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
from math import prod

grid = [line.strip() for line in Path("input.txt").read_text().strip().splitlines()]
w = len(grid[0])
if not w or any(len(line) != w or any(c not in "0123456789" for c in line) for line in grid):
    raise ValueError("Expected rectangular digit grid")
h = len(grid)
def adj(y,x):
    for a,b in ((y-1,x),(y+1,x),(y,x-1),(y,x+1)):
        if 0 <= a < h and 0 <= b < w:
            yield a,b
low = {(y,x) for y in range(h) for x in range(w)
       if all(grid[y][x] < grid[a][b] for a,b in adj(y,x))}
if PART == 1:
    print(sum(1+int(grid[y][x]) for y,x in low))
else:
    # Puzzle-domain flooded regions are separated by 9s and have one low.
    seen, sizes = set(), []
    for y in range(h):
        for x in range(w):
            if grid[y][x] == '9' or (y,x) in seen:
                continue
            seen.add((y,x))
            stack = [(y,x)]
            size = minima = 0
            while stack:
                p = stack.pop()
                size += 1
                minima += p in low
                for a,b in adj(*p):
                    if grid[a][b] != '9' and (a,b) not in seen:
                        seen.add((a,b))
                        stack.append((a,b))
            if minima != 1:
                raise ValueError("Non-nine region does not contain one strict low point")
            sizes.append(size)
    if len(sizes) < 3:
        raise ValueError("Need at least three basins")
    print(prod(sorted(sizes)[-3:]))
