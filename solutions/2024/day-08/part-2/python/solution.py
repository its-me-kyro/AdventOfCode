# 2024 Day 8 Part 2: Resonant Collinearity
# Original story: https://adventofcode.com/2024/day/8
# Problem: Count resonant antinodes along pair harmonics.
# Approach: Reduce the pair difference by the gcd to obtain the integer line step. Visit in-bounds points in both directions, including antennas, and deduplicate.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
from collections import defaultdict
from itertools import combinations
from math import gcd
g=Path("input.txt").read_text().strip().splitlines();h,w=len(g),len(g[0]);groups=defaultdict(list)
for y,row in enumerate(g):
    for x,c in enumerate(row):
        if c!='.':groups[c].append((y,x))
inside=lambda y,x:0<=y<h and 0<=x<w
nodes=set()
for points in groups.values():
    for (y,x),(v,u) in combinations(points,2):
        dy,dx=v-y,u-x
        if PART==2:
            divisor=gcd(dy,dx);dy,dx=dy//divisor,dx//divisor
        for sy,sx,ty,tx in ((y,x,-dy,-dx),(v,u,dy,dx) if PART==1 else (y,x,dy,dx)):
            a,b=(sy+ty,sx+tx) if PART==1 else (sy,sx)
            while inside(a,b):
                nodes.add((a,b))
                if PART==1:break
                a,b=a+ty,b+tx
print(len(nodes))
