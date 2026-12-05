# 2019 Day 6 Part 2: Universal Orbit Map
# Original story: https://adventofcode.com/2019/day/6
# Problem: Find minimum transfers from YOU to SAN.
# Approach: BFS between their parents in undirected orbit graph.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

TRANSFER=True

from collections import defaultdict, deque
from pathlib import Path

parent={}
edges=defaultdict(list)
for line in Path("input.txt").read_text().splitlines():
    if not line.strip(): continue
    a,b=line.strip().split(")")
    if not a or not b or a==b or b=="COM" or b in parent:
        raise ValueError("invalid orbit link")
    parent[b]=a
    edges[a].append(b)
    edges[b].append(a)
dist={"COM":0}
todo=deque(["COM"])
while todo:
    a=todo.popleft()
    for b in edges[a]:
        if b not in dist: dist[b]=dist[a]+1;todo.append(b)
if len(dist)!=len(parent)+1: raise ValueError("orbits not connected to COM")
if not TRANSFER:
    print(sum(dist.values()))
else:
    start,target=parent["YOU"],parent["SAN"]
    todo=deque([(start,0)])
    seen={start}
    while todo:
        a,n=todo.popleft()
        if a==target:
            print(n)
            break
        for b in edges[a]:
            if b not in seen:
                seen.add(b)
                todo.append((b,n+1))
