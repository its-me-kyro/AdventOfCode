# 2019 Day 20 Part 2: Donut Maze
# Original story: https://adventofcode.com/2019/day/20
# Problem: Use recursive levels.
# Approach: BFS on position and level; inner increases, outer decreases, AA/ZZ only at zero.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from collections import defaultdict, deque
from pathlib import Path

rows = Path("input.txt").read_text().splitlines()
w, h = max(map(len,rows)),len(rows)
def at(p):
    x,y=p
    return rows[y][x] if 0<=y<h and 0<=x<len(rows[y]) else " "
directions=((1,0),(-1,0),(0,1),(0,-1))
floors={(x,y) for y,r in enumerate(rows) for x,c in enumerate(r) if c=="."}
outside={(-1,-1)}
queue=deque(outside)
while queue:
    x,y=queue.popleft()
    for dx,dy in directions:
        p=x+dx,y+dy
        if -1<=p[0]<=w and -1<=p[1]<=h and at(p)==" " and p not in outside:
            outside.add(p); queue.append(p)
labels=defaultdict(list)
for x,y in floors:
    for dx,dy in directions:
        a,b=at((x+dx,y+dy)),at((x+2*dx,y+2*dy))
        if "A"<=a<="Z" and "A"<=b<="Z":
            name=a+b if dx+dy>0 else b+a
            labels[name].append(((x,y),(x+3*dx,y+3*dy) in outside))
(start,_),=labels.pop("AA")
(end,_),=labels.pop("ZZ")
portals={}
for (a,outer_a),(b,outer_b) in labels.values():
    portals[a]=(b,-1 if outer_a else 1)
    portals[b]=(a,-1 if outer_b else 1)
# Above level zero, repeating the same pair of entry/exit vertices at two
# nested levels of a shortest route would allow deleting the intervening levels.
limit=len(portals)**2 if PART==2 else 0
queue=deque([(start,0,0)])
seen={(start,0)}
while queue:
    p,depth,d=queue.popleft()
    if p==end and not depth:
        print(d);break
    x,y=p
    next_states=[((x+dx,y+dy),depth) for dx,dy in directions]
    if p in portals:
        q,delta=portals[p]
        next_states.append((q,depth+(delta if PART==2 else 0)))
    for q,k in next_states:
        if 0<=k<=limit and q in floors and (not k or q not in (start,end)) and (q,k) not in seen:
            seen.add((q,k));queue.append((q,k,d+1))
else:
    print(-1)
