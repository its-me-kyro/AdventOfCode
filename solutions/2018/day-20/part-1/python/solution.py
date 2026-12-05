# 2018 Day 20 Part 1: A Regular Map
# Original story: https://adventofcode.com/2018/day/20
# Problem: Find farthest room distance from regex route.
# Approach: Parse branches using stack of start/end position sets, add undirected doors.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 1
text=Path("input.txt").read_text()
from collections import defaultdict, deque
import sys
route=text.strip()
if not (route.startswith('^') and route.endswith('$')): raise ValueError('missing route anchors')
g=defaultdict(set); current={(0,0)}; group=[]
moves={'N':(0,-1),'S':(0,1),'E':(1,0),'W':(-1,0)}
for token in route[1:-1]:
    if token in moves:
        dx,dy=moves[token]; after=set()
        for x,y in current:
            p=(x+dx,y+dy)
            g[x,y].add(p);g[p].add((x,y));after.add(p)
        current=after
    elif token=='(':group.append((current.copy(),set()))
    elif token=='|':group[-1][1].update(current);current=group[-1][0].copy()
    elif token==')':_, ends=group.pop();ends.update(current);current=ends
    else:raise ValueError('bad token')
if group:raise ValueError('unclosed group')
dist={(0,0):0};q=deque(dist)
while q:
    p=q.popleft()
    for n in g[p]:
        if n not in dist:dist[n]=dist[p]+1;q.append(n)
threshold=int(sys.argv[2]) if len(sys.argv)==3 and sys.argv[1]=='--threshold' else 1000
print(max(dist.values()) if PART==1 else sum(x>=threshold for x in dist.values()))
