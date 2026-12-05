# 2023 Day 17 Part 1: Clumsy Crucible
# Original story: https://adventofcode.com/2023/day/17
# Problem: Find minimum heat loss under straight-run limit three.
# Approach: Dijkstra with position, direction, run length; disallow reverse and fourth straight step.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
from pathlib import Path
from heapq import heappush, heappop

g = [list(map(int, row)) for row in Path("input.txt").read_text().splitlines()]
H, W = len(g), len(g[0])
assert W and all(len(row) == W for row in g)
D = [(0,1),(1,0),(0,-1),(-1,0)]
low, high = (1,3) if PART == 1 else (4,10)

def solve():
    start = (0,0,-1,0)
    dist = {start:0}
    queue = [(0,start)]
    while queue:
        loss, state = heappop(queue)
        if dist[state] != loss: continue
        y,x,d,n = state
        if (y,x) == (H-1,W-1) and (d == -1 or n >= low):
            return loss
        for k,(dy,dx) in enumerate(D):
            a,b = y+dy,x+dx
            if not (0 <= a < H and 0 <= b < W): continue
            if d != -1 and (k == (d+2)%4 or (k != d and n < low)): continue
            nn = n+1 if k == d else 1
            if nn > high: continue
            nxt = (a,b,k,nn)
            cost = loss + g[a][b]
            if nxt not in dist or cost < dist[nxt]:
                dist[nxt] = cost
                heappush(queue,(cost,nxt))
    return -1

print(solve())
