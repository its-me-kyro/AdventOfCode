# 2021 Day 15 Part 2: Chiton
# Original story: https://adventofcode.com/2021/day/15
# Problem: Find risk in 5x tiled grid.
# Approach: Compute wrapped risk from base cell and tile offsets, reuse Dijkstra.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from heapq import heappush, heappop
from pathlib import Path

PART = 2
grid = [[int(c) for c in row] for row in Path("input.txt").read_text().splitlines()]
h, w = len(grid), len(grid[0])
assert all(len(row) == w and all(1 <= x <= 9 for x in row) for row in grid)
tiles = 1 if PART == 1 else 5
H, W = h * tiles, w * tiles
dist = [float("inf")] * (H * W)
dist[0] = 0
queue = [(0, 0)]
while queue:
    cost, v = heappop(queue)
    if cost != dist[v]:
        continue
    if v == H*W-1:
        print(cost)
        break
    y, x = divmod(v, W)
    for yy, xx in ((y-1,x),(y+1,x),(y,x-1),(y,x+1)):
        if 0 <= yy < H and 0 <= xx < W:
            risk = (grid[yy % h][xx % w] + yy // h + xx // w - 1) % 9 + 1
            u = yy * W + xx
            if cost + risk < dist[u]:
                dist[u] = cost + risk
                heappush(queue, (dist[u], u))
