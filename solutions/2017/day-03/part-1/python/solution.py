# 2017 Day 3 Part 1: Spiral Memory
# Original story: https://adventofcode.com/2017/day/3
# Problem: Find Manhattan distance of an integer in square spiral.
# Approach: Find enclosing odd-square ring and distance to nearest side midpoint.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 1
text = Path("input.txt").read_text().strip()
n=int(text)
if PART==1:
    if n==1:print(0)
    else:
        r=0
        while (2*r+1)**2<n:r+=1
        print(r+min(abs(n-((2*r+1)**2-r-2*r*i)) for i in range(4)))
else:
    cells={(0,0):1};x=y=0;steps=1;direction=0;ds=[(1,0),(0,1),(-1,0),(0,-1)]
    while True:
        for _ in range(2):
            dx,dy=ds[direction%4]
            for _ in range(steps):
                x+=dx;y+=dy
                v=sum(cells.get((x+i,y+j),0) for i in (-1,0,1) for j in (-1,0,1))
                if v>n:print(v);raise SystemExit
                cells[x,y]=v
            direction+=1
        steps+=1
