# 2022 Day 12 Part 2: Hill Climbing Algorithm
# Original story: https://adventofcode.com/2022/day/12
# Problem: Find shortest from any lowest-height cell.
# Approach: Reverse BFS from E with reversed elevation constraint and minimize distance over height a.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from collections import deque
from pathlib import Path
PART = 2
rows = Path("input.txt").read_text().splitlines()
if not rows or not rows[0] or any(len(r) != len(rows[0]) for r in rows):
    raise ValueError("expected a nonempty rectangular map")
h, w = len(rows), len(rows[0])
def locate(ch):
    return next((x,y) for y,r in enumerate(rows) for x,c in enumerate(r) if c == ch)
start, end = locate("S"), locate("E")
heights = [[ord({'S':'a','E':'z'}.get(c,c))-97 for c in r] for r in rows]
dist = {end: 0}
q = deque([end])
while q:
    x,y = q.popleft()
    for u,v in ((x+1,y),(x-1,y),(x,y+1),(x,y-1)):
        # Reverse the forward constraint destination <= source + 1.
        if 0 <= u < w and 0 <= v < h and (u,v) not in dist and heights[v][u]+1 >= heights[y][x]:
            dist[u,v] = dist[x,y]+1
            q.append((u,v))
print(dist.get(start,-1) if PART == 1 else min((d for (x,y),d in dist.items() if heights[y][x] == 0), default=-1))
