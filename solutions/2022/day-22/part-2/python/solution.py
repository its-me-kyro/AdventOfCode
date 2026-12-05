# 2022 Day 22 Part 2: Monkey Map
# Original story: https://adventofcode.com/2022/day/22
# Problem: Walk folded cube.
# Approach: Infer face size/net orientations in 3D; map edge coordinates and headings to adjacent face, then simulate.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART=2
from pathlib import Path
from collections import Counter,deque
from math import isqrt
import re
lines=Path("input.txt").read_text().rstrip().splitlines()
path=lines[-1].strip()
g={(r,c):ch for r,row in enumerate(lines[:-2]) for c,ch in enumerate(row) if ch in ".#"}
r=min(x for x,_ in g);c=min(y for x,y in g if x==r and g[x,y]==".");d=0
dirs=((0,1),(1,0),(0,-1),(-1,0))
neg=lambda v:tuple(-x for x in v)
height=max(x for x,_ in g)+1;width=max(y for _,y in g)+1
if PART==2:
    offset_r=min(x for x,_ in g);offset_c=min(y for _,y in g)
    n=isqrt(len(g)//6)
    if not n or 6*n*n!=len(g):raise ValueError("map is not six equal square faces")
    face=lambda r,c:((r-offset_r)//n,(c-offset_c)//n)
    areas=Counter(face(r,c) for r,c in g)
    if len(areas)!=6 or any(v!=n*n for v in areas.values()):raise ValueError("incomplete cube faces")
    start=face(r,c);ori={start:((1,0,0),(0,1,0),(0,0,1))};q=deque([start])
    while q:
        f=q.popleft(); u,v,w=ori[f]
        folds=((neg(w),v,u),(u,neg(w),v),(w,v,neg(u)),(u,w,neg(v)))
        for (a,b),o in zip(dirs,folds):
            nb=(f[0]+a,f[1]+b)
            if nb not in areas:continue
            if nb in ori:
                if ori[nb]!=o:raise ValueError("inconsistent cube fold")
            else:ori[nb]=o;q.append(nb)
    by_normal={o[2]:f for f,o in ori.items()}
    if len(by_normal)!=6:raise ValueError("not a cube net")
    def warp(r,c,d):
        u,v,w=ori[face(r,c)]
        f=by_normal[(u,v,neg(u),neg(v))[d]];a,b,_=ori[f]
        nd=(a,b,neg(a),neg(b)).index(neg(w))
        same_axis=v if d%2==0 else u
        new_axis=b if nd%2==0 else a
        t=(r-offset_r)%n if d%2==0 else (c-offset_c)%n
        if new_axis==neg(same_axis):t=n-1-t
        elif new_axis!=same_axis:raise ValueError("mismatched edge axes")
        y,x=((t,0),(0,t),(t,n-1),(n-1,t))[nd]
        return offset_r+f[0]*n+y,offset_c+f[1]*n+x,nd
for token in re.findall(r"\d+|[LR]",path):
    if token in "LR":d=(d+(1 if token=="R" else -1))%4;continue
    for _ in range(int(token)):
        dy,dx=dirs[d];y,x,nd=r+dy,c+dx,d
        if (y,x) not in g:
            if PART==2:y,x,nd=warp(r,c,d)
            else:
                while (y%height,x%width) not in g:y+=dy;x+=dx
                y,x=y%height,x%width
        if g[y,x]=="#":break
        r,c,d=y,x,nd
print(1000*(r+1)+4*(c+1)+d)
