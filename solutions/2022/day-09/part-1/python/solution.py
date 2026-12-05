# 2022 Day 9 Part 1: Rope Bridge
# Original story: https://adventofcode.com/2022/day/9
# Problem: Count tail positions of two-knot rope.
# Approach: Move head then adjust tail by sign of each delta when Chebyshev distance exceeds one.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
from pathlib import Path
dirs={'R':(1,0),'L':(-1,0),'U':(0,1),'D':(0,-1)}
rope=[(0,0)]*(2 if PART==1 else 10)
seen={(0,0)}
for line in Path('input.txt').read_text().splitlines():
    if not line.strip(): continue
    c,n=line.split();dx,dy=dirs[c]
    n=int(n)
    if n<0: raise ValueError('Negative step count')
    for _ in range(n):
        x,y=rope[0];rope[0]=(x+dx,y+dy)
        for i in range(1,len(rope)):
            x,y=rope[i];a,b=rope[i-1]
            if max(abs(a-x),abs(b-y))<=1: break
            rope[i]=(x+(a>x)-(a<x),y+(b>y)-(b<y))
        seen.add(rope[-1])
print(len(seen))
