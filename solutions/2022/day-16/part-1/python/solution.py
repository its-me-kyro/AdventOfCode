# 2022 Day 16 Part 1: Proboscidea Volcanium
# Original story: https://adventofcode.com/2022/day/16
# Problem: Maximize pressure released in 30 minutes.
# Approach: Compute shortest paths between useful valves and use bitmask DP over time/location/opened valves.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import re
from collections import deque

g, rates = {},{}
for line in Path("input.txt").read_text().splitlines():
    if not line.strip(): continue
    names=re.findall(r'[A-Z]{2}',line)
    g[names[0]]=names[1:]
    rates[names[0]]=int(re.search(r'\d+',line)[0])
active=[v for v,r in rates.items() if r>0]
n=len(active)
dist={}
for src in set(active+['AA']):
    d={src:0}; q=deque([src])
    while q:
        for p in g[v:=q.popleft()]:
            if p not in d:
                d[p]=d[v]+1
                q.append(p)
    dist[src]=[d.get(v,10**9) for v in active]
best=[0]*(1<<n)
seen={}
def visit(v, time, mask, score):
    key=(v,time,mask)
    if seen.get(key,-1)>=score: return
    seen[key]=score
    best[mask]=max(best[mask],score)
    for i,(next_v,d) in enumerate(zip(active,dist[v])):
        t=time-d-1
        if t>0 and not mask>>i&1:
            visit(next_v,t,mask|1<<i,score+t*rates[next_v])
visit('AA',30 if 1==1 else 26,0,0)
if 1==1: print(max(best))
else:
    subset=best[:]
    for i in range(n):
        bit=1<<i
        for m in range(1<<n):
            if m&bit: subset[m]=max(subset[m],subset[m^bit])
    print(max(score+subset[(1<<n)-1-m] for m,score in enumerate(best)))
