# 2018 Day 23 Part 2: Experimental Emergency Teleportation
# Original story: https://adventofcode.com/2018/day/23
# Problem: Find point in most ranges nearest origin.
# Approach: Branch-and-bound cubes prioritized by possible bot count, minimum origin distance and size.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 2
text=Path("input.txt").read_text()
import re,heapq
bots=[tuple(map(int,re.findall(r'-?\d+',line))) for line in text.splitlines() if line.strip()]
if PART==1:
    x,y,z,r=max(bots,key=lambda b:b[3])
    print(sum(abs(a-x)+abs(b-y)+abs(c-z)<=r for a,b,c,_ in bots))
else:
    lo=[min(b[i]-b[3] for b in bots) for i in range(3)]
    hi=[max(b[i]+b[3] for b in bots) for i in range(3)]
    size=1
    while size<max(h-l+1 for l,h in zip(lo,hi)):size*=2
    def dist(p,c,s):return sum(max(l-v,v-(l+s-1),0) for v,l in zip(p,c))
    q=[]
    def push(c,s):
        count=sum(dist(b,c,s)<=b[3] for b in bots)
        if count:heapq.heappush(q,(-count,dist((0,0,0),c,s),s,c))
    push(lo,size)
    while q:
        _,d,s,(x,y,z)=heapq.heappop(q)
        if s==1:print(d);break
        h=s//2
        for dx in (0,h):
            for dy in (0,h):
                for dz in (0,h):push((x+dx,y+dy,z+dz),h)
