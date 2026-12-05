# 2019 Day 18 Part 1: Many-Worlds Interpretation
# Original story: https://adventofcode.com/2019/day/18
# Problem: Find shortest route collecting all keys.
# Approach: Precompute reachable key paths with door requirements, Dijkstra on positions and key bitmask.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
from collections import deque
from functools import lru_cache
from heapq import heappop, heappush
from pathlib import Path

grid = { (x,y): c for y,line in enumerate(Path("input.txt").read_text().splitlines())
         for x,c in enumerate(line) if c != "#" and c != " " }
starts = [p for p,c in grid.items() if c == "@"]
if PART == 2 and len(starts) == 1:
    x,y = starts[0]
    for dx,dy in ((0,0),(1,0),(-1,0),(0,1),(0,-1)):
        grid.pop((x+dx,y+dy),None)
    starts = [(x+dx,y+dy) for dx in (-1,1) for dy in (-1,1)]
    for p in starts:
        grid[p] = "@"
if len(starts) != (1 if PART == 1 else 4):
    raise ValueError("Unexpected entrance count")
target = sum(1 << (ord(c)-97) for c in set(grid.values()) if "a" <= c <= "z")
starts = tuple(sorted(starts))

@lru_cache(None)
def reachable(p, keys):
    queue = deque([(p,0)])
    seen = {p}
    out = []
    while queue:
        (x,y),dist = queue.popleft()
        for q in ((x+1,y),(x-1,y),(x,y+1),(x,y-1)):
            c = grid.get(q)
            if c is None or q in seen:
                continue
            if "A" <= c <= "Z" and not keys & 1 << (ord(c)-65):
                continue
            seen.add(q)
            if "a" <= c <= "z":
                bit = 1 << (ord(c)-97)
                if not keys & bit:
                    out.append((q,bit,dist+1))
                    continue
            queue.append((q,dist+1))
    return out

heap = [(0,starts,0)]
best = {(starts,0):0}
while heap:
    dist,robots,keys = heappop(heap)
    if best[(robots,keys)] != dist:
        continue
    if keys == target:
        print(dist)
        break
    for i,p in enumerate(robots):
        for q,bit,delta in reachable(p,keys):
            moved = tuple(sorted(robots[:i]+(q,)+robots[i+1:]))
            state = moved,keys|bit
            cost = dist+delta
            if cost < best.get(state,float("inf")):
                best[state] = cost
                heappush(heap,(cost,*state))
else:
    print(-1)
