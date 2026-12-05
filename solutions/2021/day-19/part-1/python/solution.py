# 2021 Day 19 Part 1: Beacon Scanner
# Original story: https://adventofcode.com/2021/day/19
# Problem: Count unique beacons after aligning scanners.
# Approach: Try 24 proper rotations, vote on translation for overlapping beacon pairs, accept 12 matches and merge.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import itertools
from collections import Counter, deque

PART = 1
scanners=[]
for line in Path('input.txt').read_text().splitlines():
    if line.startswith('--- scanner '):
        scanners.append([])
    elif line.strip():
        point=tuple(map(int,line.split(',')))
        if len(point)!=3:
            raise ValueError('Expected 3D beacon')
        scanners[-1].append(point)
if not scanners or any(not s or len(s)!=len(set(s)) for s in scanners):
    raise ValueError('Empty scanner or duplicate local reading')

rots=[]
for p in itertools.permutations(range(3)):
    parity=(-1)**sum(p[i]>p[j] for i in range(3) for j in range(i+1,3))
    for s in itertools.product((1,-1),repeat=3):
        if parity*s[0]*s[1]*s[2]==1:
            rots.append((p,s))

def match(a,b):
    for perm,sign in rots:
        rb=[tuple(q[j]*v for j,v in zip(perm,sign)) for q in b]
        hits=Counter()
        for x,y,z in a:
            for u,v,w in rb:
                delta=(x-u,y-v,z-w)
                hits[delta]+=1
                if hits[delta]>=12:
                    dx,dy,dz=delta
                    return [(u+dx,v+dy,w+dz) for u,v,w in rb],delta
    return None

ready=deque([0]); aligned={0:scanners[0]}; origins={0:(0,0,0)}
todo=set(range(1,len(scanners)))
while ready:
    i=ready.popleft()
    for j in sorted(todo):
        result=match(aligned[i],scanners[j])
        if result is not None:
            aligned[j],origins[j]=result
            todo.remove(j);ready.append(j)
if todo:
    raise ValueError('Disconnected scanner overlap graph')
if PART==1:
    print(len({p for points in aligned.values() for p in points}))
else:
    print(max(sum(abs(x-y) for x,y in zip(a,b)) for a in origins.values() for b in origins.values()))
