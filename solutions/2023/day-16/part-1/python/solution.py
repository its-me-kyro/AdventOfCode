# 2023 Day 16 Part 1: The Floor Will Be Lava
# Original story: https://adventofcode.com/2023/day/16
# Problem: Count energized cells from starting beam.
# Approach: Traverse states (cell,direction), split/reflect per tile, stop repeats.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
from pathlib import Path

g = Path("input.txt").read_text().splitlines()
H, W = len(g), len(g[0])
assert W and all(len(row) == W for row in g)
# Directions: east, south, west, north.
D = [(0,1),(1,0),(0,-1),(-1,0)]
def energize(y, x, d):
    stack = [(y,x,d)]
    seen = set()
    while stack:
        y,x,d = stack.pop()
        if not (0 <= y < H and 0 <= x < W) or (y,x,d) in seen:
            continue
        seen.add((y,x,d))
        tile = g[y][x]
        if tile == "/": dirs = (3-d,)
        elif tile == "\\": dirs = (d^1,)
        elif tile == "|" and d % 2 == 0: dirs = (1,3)
        elif tile == "-" and d % 2 == 1: dirs = (0,2)
        elif tile in ".|-": dirs = (d,)
        else: raise ValueError("unknown tile")
        for k in dirs:
            dy, dx = D[k]
            stack.append((y+dy, x+dx, k))
    return len({(y,x) for y,x,_ in seen})

if PART == 1:
    print(energize(0,0,0))
else:
    starts = [(y,0,0) for y in range(H)] + [(y,W-1,2) for y in range(H)]
    starts += [(0,x,1) for x in range(W)] + [(H-1,x,3) for x in range(W)]
    print(max(energize(*start) for start in starts))
