# 2023 Day 22 Part 1: Sand Slabs
# Original story: https://adventofcode.com/2023/day/22
# Problem: Count bricks safely removable after settling.
# Approach: Sort by bottom z, drop to highest overlapping support, build support graph.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path

PART=1
bricks=[]
for row in Path("input.txt").read_text().splitlines():
    if not row.strip():continue
    a,b=[list(map(int,end.split(","))) for end in row.split("~")]
    lo=tuple(map(min,zip(a,b)));hi=tuple(map(max,zip(a,b)))
    if len(lo)!=3 or sum(x!=y for x,y in zip(lo,hi))>1 or lo[2]<1:raise ValueError("invalid brick")
    bricks.append((*lo,*hi))
bricks.sort(key=lambda b:b[2])
laid=[];supports=[]; supported=[[] for _ in bricks]
for i,(x1,y1,z1,x2,y2,z2) in enumerate(bricks):
    floor=0;touch=[]
    for j,(a,b,c,d,top) in enumerate(laid):
        if max(x1,a)<=min(x2,c) and max(y1,b)<=min(y2,d):
            if top>floor:floor=top;touch=[]
            if top==floor:touch.append(j)
    if floor>=z1:raise ValueError("overlapping input bricks")
    laid.append((x1,y1,x2,y2,floor+1+z2-z1)); supports.append(len(touch))
    for j in touch:supported[j].append(i)
if PART==1:
    print(sum(all(supports[j]>1 for j in kids) for kids in supported))
else:
    total=0
    for i in range(len(bricks)):
        left=supports.copy();fallen=[i]
        for j in fallen:
            for k in supported[j]:
                left[k]-=1
                if left[k]==0:fallen.append(k)
        total+=len(fallen)-1
    print(total)
