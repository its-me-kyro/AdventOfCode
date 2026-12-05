# 2022 Day 24 Part 1: Blizzard Basin
# Original story: https://adventofcode.com/2022/day/24
# Problem: Find earliest arrival through moving hazards.
# Approach: Precompute blocked sets modulo lcm(interior width,height); BFS on location and time phase including wait.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART=1
from pathlib import Path
from math import lcm
from collections import deque
g=Path("input.txt").read_text().splitlines()
h,w=len(g)-2,len(g[0])-2
if min(h,w)<1 or any(len(s)!=w+2 for s in g): raise ValueError("invalid valley")
start=(-1,g[0].index(".")-1);end=(h,g[-1].index(".")-1)
period=lcm(h,w)
def trip(a,b,t):
    q=deque([(a[0],a[1],t)]); seen={(a[0],a[1],t%period)}
    while q:
        r,c,t=q.popleft();t+=1
        for dr,dc in ((0,0),(1,0),(-1,0),(0,1),(0,-1)):
            x,y=r+dr,c+dc
            if (x,y)==b:return t
            if (x,y)!=a:
                if not (0<=x<h and 0<=y<w):continue
                if (g[x+1][(y-t)%w+1]==">" or g[x+1][(y+t)%w+1]=="<" or
                    g[(x-t)%h+1][y+1]=="v" or g[(x+t)%h+1][y+1]=="^"):continue
            state=(x,y,t%period)
            if state not in seen:seen.add(state);q.append((x,y,t))
    raise ValueError("no route")
t=trip(start,end,0)
print(t if PART==1 else trip(start,end,trip(end,start,t)))
