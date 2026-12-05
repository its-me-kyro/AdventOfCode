# 2024 Day 23 Part 2: LAN Party
# Original story: https://adventofcode.com/2024/day/23
# Problem: Find largest clique and output sorted names.
# Approach: Use Bron-Kerbosch with pivoting and branch-and-bound.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path

PART=2
adj={}
for line in Path('input.txt').read_text().split():
    a,b=line.split('-')
    adj.setdefault(a,set());adj.setdefault(b,set())
    if a!=b:adj[a].add(b);adj[b].add(a)
names=sorted(adj)
if PART==1:
    count=0
    for a in names:
        for b in adj[a]:
            if b<=a:continue
            for c in adj[a]&adj[b]:
                if c>b and any(x.startswith('t') for x in (a,b,c)):count+=1
    print(count)
else:
    best=[]
    def search(clique, possible, rejected):
        global best
        if len(clique)+len(possible)<len(best):return
        if not possible and not rejected:
            candidate=sorted(clique)
            if len(candidate)>len(best) or len(candidate)==len(best) and candidate<best:
                best=candidate
            return
        pivot=max(possible|rejected,key=lambda n:len(possible&adj[n]),default=None)
        branches=possible-adj[pivot] if pivot is not None else possible.copy()
        for v in sorted(branches):
            search(clique+[v],possible&adj[v],rejected&adj[v])
            possible.remove(v);rejected.add(v)
    search([],set(names),set())
    print(','.join(best))
