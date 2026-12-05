# 2025 Day 9 Part 2: Movie Theater
# Original story: https://adventofcode.com/2025/day/9
# Problem: Require rectangle filled by red/green polygon tiles.
# Approach: Coordinate-compress polygon boundaries and mark interior/exterior; test each candidate rectangle for no exterior cells with prefix sums.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 2
text = Path("input.txt").read_text()
from itertools import combinations
from collections import deque
p=[tuple(map(int,line.split(','))) for line in text.splitlines() if line.strip()]
def area(a,b):return (abs(a[0]-b[0])+1)*(abs(a[1]-b[1])+1)
if PART==1:print(max(area(a,b) for a,b in combinations(p,2)))
else:
    xs=sorted({v for x,y in p for v in (x,x+1)}|{min(x for x,y in p)-1,max(x for x,y in p)+2});ys=sorted({v for x,y in p for v in (y,y+1)}|{min(y for x,y in p)-1,max(y for x,y in p)+2})
    xi={x:i for i,x in enumerate(xs)};yi={y:i for i,y in enumerate(ys)};w=len(xs)-1;h=len(ys)-1;g=[bytearray(w) for _ in range(h)]
    for (a,b),(c,d) in zip(p,p[1:]+p[:1]):
        l,r=sorted((a,c));t,u=sorted((b,d))
        for y in range(yi[t],yi[u+1]):g[y][xi[l]:xi[r+1]]=b'\1'*(xi[r+1]-xi[l])
    q=deque([(0,0)]);g[0][0]=2
    while q:
        x,y=q.popleft()
        for a,b in ((x-1,y),(x+1,y),(x,y-1),(x,y+1)):
            if 0<=a<w and 0<=b<h and not g[b][a]:g[b][a]=2;q.append((a,b))
    pref=[[0]*(w+1) for _ in range(h+1)]
    for y in range(h):
        run=0
        for x in range(w):run+=g[y][x]==2;pref[y+1][x+1]=pref[y][x+1]+run
    best=0
    for a,b in combinations(p,2):
        v=area(a,b)
        if v<=best:continue
        l,r=sorted((a[0],b[0]));t,u=sorted((a[1],b[1]));l,r,t,u=xi[l],xi[r+1],yi[t],yi[u+1]
        if pref[u][r]-pref[u][l]-pref[t][r]+pref[t][l]==0:best=v
    print(best)
