# 2021 Day 23 Part 1: Amphipod
# Original story: https://adventofcode.com/2021/day/23
# Problem: Find minimum energy to organize rooms.
# Approach: Dijkstra on hallway and rooms; generate legal moves and cost distance*type weight.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
from heapq import heappop, heappush
import re
PART = 1
rows = [m.group(1) for s in Path('input.txt').read_text().splitlines() if (m:=re.fullmatch(r'\s*#([.A-D]{11})#\s*',s))]
hall = rows[0] if rows else '.'*11
room_rows = [re.findall('[A-D.]',s) for s in Path('input.txt').read_text().splitlines()]
room_rows = [r for r in room_rows if len(r)==4]
if PART == 2 and len(room_rows)==2:
    room_rows[1:1] = [list('DCBA'),list('DBAC')]
n=len(room_rows)
if n not in (2,4): raise ValueError('invalid room depth')
start=hall+''.join(''.join(r) for r in zip(*room_rows))
goal='.'*11+''.join(c*n for c in 'ABCD')
door=(2,4,6,8)
stops=(0,1,3,5,7,9,10)
energy=(1,10,100,1000)
def corridor(s,a,b):
    step=1 if a<b else -1
    return all(s[k]=='.' for k in range(a+step,b+step,step))
def swap(s,a,b):
    t=list(s);t[a],t[b]=t[b],t[a];return ''.join(t)
def moves(s):
    rooms=[s[11+i*n:11+(i+1)*n] for i in range(4)]
    def slot(i,c):
        r=rooms[i]
        return r.rfind('.') if all(x in ('.',c) for x in r) else -1
    for j in stops:
        c=s[j]
        if c=='.':continue
        i=ord(c)-65; k=slot(i,c)
        if k>=0 and corridor(s,j,door[i]):
            yield (abs(j-door[i])+k+1)*energy[i],swap(s,j,11+i*n+k)
    for i,r in enumerate(rooms):
        k=next((j for j,x in enumerate(r) if x!='.'),-1)
        if k<0:continue
        c=r[k];target=ord(c)-65
        if target==i and all(x==c for x in r[k:]):continue
        a=11+i*n+k
        if target!=i:
            j=slot(target,c)
            if j>=0 and corridor(s,door[i],door[target]):
                yield (k+1+abs(door[i]-door[target])+j+1)*energy[target],swap(s,a,11+target*n+j)
        for j in stops:
            if corridor(s,door[i],j):
                yield (abs(j-door[i])+k+1)*energy[target],swap(s,a,j)
best={start:0}; q=[(0,start)]
while q:
    cost,s=heappop(q)
    if best[s]!=cost: continue
    if s==goal:
        print(cost);break
    for step,t in moves(s):
        v=cost+step
        if v<best.get(t,float('inf')):
            best[t]=v;heappush(q,(v,t))
else: raise ValueError('burrow cannot be organized')
