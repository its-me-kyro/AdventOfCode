# 2024 Day 6 Part 2: Guard Gallivant
# Original story: https://adventofcode.com/2024/day/6
# Problem: Count obstacle placements causing loops.
# Approach: Try visited path cells except start, simulate tracking (position,direction) repeats.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
g=Path("input.txt").read_text().strip().splitlines()
h,w=len(g),len(g[0]); n=h*w
walls={y*w+x for y,row in enumerate(g) for x,c in enumerate(row) if c=='#'}
start,heading=next((y*w+x,"^>v<".index(c)) for y,row in enumerate(g) for x,c in enumerate(row) if c in "^>v<")
forward=[]
for p in range(n):
    y,x=divmod(p,w)
    forward.extend((p-w if y else -1,p+1 if x+1<w else -1,p+w if y+1<h else -1,p-1 if x else -1))
normal=[-1 if q<0 else ((s//4)*4+(s+1)%4 if q in walls else q*4+s%4) for s,q in enumerate(forward)]
marks=[0]*(n*4); visited=set()
def walk(block, run, collect=False):
    state=start*4+heading
    while state>=0 and marks[state]!=run:
        marks[state]=run
        if collect:visited.add(state//4)
        state=state//4*4+(state+1)%4 if block>=0 and forward[state]==block else normal[state]
    return state>=0
baseline_loop=walk(-1,1,True)
if PART==1: print(len(visited))
else:
    candidates=visited-{start}
    unchanged=n-len(walls)-len(visited) if baseline_loop else 0
    print(unchanged+sum(walk(q,run) for run,q in enumerate(candidates,2)))
