# 2023 Day 23 Part 1: A Long Walk
# Original story: https://adventofcode.com/2023/day/23
# Problem: Find longest simple hike with slopes.
# Approach: Compress degree-two corridors into weighted graph respecting slope directions; DFS simple paths.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

"""Find a longest simple hike after lossless corridor compression."""
from pathlib import Path

PART = 1
rows = Path("input.txt").read_text().rstrip("\r\n").splitlines()
if not rows or not rows[0] or any(len(row) != len(rows[0]) for row in rows):
    raise ValueError("expected a rectangular trail map")
height, width = len(rows), len(rows[0])
steps = ((-1, 0), (0, 1), (1, 0), (0, -1))
tiles = {r * width + c for r, row in enumerate(rows) for c, t in enumerate(row) if t != "#"}
top = [i for i in sorted(tiles) if i < width]
bottom = [i for i in sorted(tiles) if i >= (height - 1) * width]
if len(top) != 1 or len(bottom) != 1:
    raise ValueError("expected a single entrance and exit")
start, end = top[0], bottom[0]
neighbors = {}
forced = {}
for i in tiles:
    y, x = divmod(i, width)
    neighbors[i] = [ny * width + nx for dy, dx in steps
                    if 0 <= (ny := y + dy) < height and 0 <= (nx := x + dx) < width
                    and ny * width + nx in tiles]
    tile = rows[y][x]
    if PART == 1 and tile in "^>v<":
        dy, dx = steps["^>v<".index(tile)]
        ny, nx = y + dy, x + dx
        forced[i] = ny * width + nx if 0 <= ny < height and 0 <= nx < width else -1
junctions = {i for i in tiles if len(neighbors[i]) != 2} | {start, end}
ordered = sorted(junctions)
identifier = {i: n for n, i in enumerate(ordered)}
graph = [[] for _ in ordered]
for origin in ordered:
    for nxt in neighbors[origin]:
        if origin in forced and forced[origin] != nxt:
            continue
        prev, cur, length = origin, nxt, 1
        while cur not in junctions:
            one, two = neighbors[cur]
            step = two if one == prev else one
            if cur in forced and forced[cur] != step:
                break
            prev, cur, length = cur, step, length + 1
        else:
            if cur != origin:
                graph[identifier[origin]].append((identifier[cur], length))
for edges in graph:
    edges.sort(key=lambda edge: -edge[1])
goal = identifier[end]
best = -1

def can_reach(node, used):
    seen = used
    todo = [node]
    while todo:
        here = todo.pop()
        if here == goal:
            return True
        for nxt, _ in graph[here]:
            bit = 1 << nxt
            if not seen & bit:
                seen |= bit
                todo.append(nxt)
    return False

def visit(node, used, distance):
    global best
    if node == goal:
        best = max(best, distance)
        return
    if can_reach(node, used):
        for nxt, weight in graph[node]:
            bit = 1 << nxt
            if not used & bit:
                visit(nxt, used | bit, distance + weight)

visit(identifier[start], 1 << identifier[start], 0)
if best < 0:
    raise ValueError("there is no legal path")
print(best)
