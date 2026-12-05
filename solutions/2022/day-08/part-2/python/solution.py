# 2022 Day 8 Part 2: Treetop Tree House
# Original story: https://adventofcode.com/2022/day/8
# Problem: Find maximum scenic score.
# Approach: Compute viewing distance in each direction to first equal-or-higher tree; multiply.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
g=Path('input.txt').read_text().split()
if not g or any(len(r)!=len(g[0]) or any(c not in '0123456789' for c in r) for r in g): raise ValueError('Expected a rectangular digit grid')
h,w=len(g),len(g[0])
scores=[[1]*w for _ in g]; visible=[[False]*w for _ in g]
def scan(points):
    blockers=[]
    for i,(x,y) in enumerate(points):
        z=g[y][x]
        while blockers and blockers[-1][1]<z: blockers.pop()
        if blockers: scores[y][x]*=i-blockers[-1][0]
        else: visible[y][x]=True;scores[y][x]*=i
        blockers.append((i,z))
for y in range(h):
    row=[(x,y) for x in range(w)];scan(row);scan(reversed(row))
for x in range(w):
    col=[(x,y) for y in range(h)];scan(col);scan(reversed(col))
print(sum(map(sum,visible)) if PART==1 else max(map(max,scores)))
