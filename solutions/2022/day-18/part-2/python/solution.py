# 2022 Day 18 Part 2: Boiling Boulders
# Original story: https://adventofcode.com/2022/day/18
# Problem: Count only exterior surface.
# Approach: Flood-fill air in padded bounding box and count faces adjacent to reachable air.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
from collections import deque
cubes={tuple(map(int,s.split(','))) for s in Path("input.txt").read_text().splitlines() if s.strip()}
dirs=[(1,0,0),(-1,0,0),(0,1,0),(0,-1,0),(0,0,1),(0,0,-1)]
def adjacent(p):
    for d in dirs:
        yield tuple(x+y for x,y in zip(p,d))
if not cubes: print(0)
elif 2==1: print(sum(q not in cubes for p in cubes for q in adjacent(p)))
else:
    lower=tuple(min(col)-1 for col in zip(*cubes))
    upper=tuple(max(col)+1 for col in zip(*cubes))
    q=deque([lower]); seen={lower}; area=0
    while q:
        for v in adjacent(q.popleft()):
            if v in cubes: area+=1
            elif v not in seen and all(a<=x<=b for a,x,b in zip(lower,v,upper)):
                seen.add(v);q.append(v)
    print(area)
