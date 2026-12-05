# 2022 Day 14 Part 1: Regolith Reservoir
# Original story: https://adventofcode.com/2022/day/14
# Problem: Count sand resting before falling into abyss.
# Approach: Parse rock segments; simulate down/down-left/down-right priority until abyss.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

import re
from pathlib import Path
PART = 1
occupied = set()
for row in Path("input.txt").read_text().splitlines():
    path = [tuple(map(int,m)) for m in re.findall(r"(-?\d+),(-?\d+)",row)]
    if not path: continue
    occupied.add(path[0])
    for (x,y),(u,v) in zip(path,path[1:]):
        dx=(u>x)-(u<x);dy=(v>y)-(v<y)
        if dx and dy: raise ValueError("diagonal rock")
        while (x,y)!=(u,v):
            x+=dx;y+=dy;occupied.add((x,y))
deep = max(0, max((y for _,y in occupied),default=0))
floor = deep+2
source = (500,0)
stack = [] if source in occupied else [source]
count = 0
# After a grain settles, its last descent prefix is unchanged for the next grain.
while stack:
    x,y=stack[-1]
    if PART==1 and y>deep: break
    if PART==1 or y+1<floor:
        for u in (x,x-1,x+1):
            if (u,y+1) not in occupied:
                stack.append((u,y+1))
                break
        else:
            occupied.add(stack.pop());count+=1
        continue
    occupied.add(stack.pop());count+=1
print(count)
