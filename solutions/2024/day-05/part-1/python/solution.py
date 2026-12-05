# 2024 Day 5 Part 1: Print Queue
# Original story: https://adventofcode.com/2024/day/5
# Problem: Sum middle pages of correctly ordered updates.
# Approach: Check applicable precedence pairs using position map.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
from pathlib import Path
from heapq import heapify,heappop,heappush
a,b=Path("input.txt").read_text().strip().split('\n\n',1)
rules={tuple(map(int,line.split('|'))) for line in a.splitlines()}
answer=0
for line in b.splitlines():
    order=list(map(int,line.split(','))); pos={v:i for i,v in enumerate(order)}
    if len(pos)!=len(order):raise ValueError("duplicate print page")
    edges=[(u,v) for u,v in rules if u in pos and v in pos]
    correct=all(pos[u]<pos[v] for u,v in edges)
    if correct:
        if PART==1:answer+=order[len(order)//2]
    elif PART==2:
        followers={v:[] for v in order}; indegree=dict.fromkeys(order,0)
        for u,v in edges:followers[u].append(v);indegree[v]+=1
        queue=[pos[v] for v in order if not indegree[v]];heapify(queue);fixed=[]
        while queue:
            u=order[heappop(queue)];fixed.append(u)
            for v in followers[u]:
                indegree[v]-=1
                if not indegree[v]:heappush(queue,pos[v])
        if len(fixed)!=len(order):raise ValueError("cyclic rules for this update")
        answer+=fixed[len(fixed)//2]
print(answer)
