# 2023 Day 21 Part 2: Step Counter
# Original story: https://adventofcode.com/2023/day/21
# Problem: Count on infinite repeated tile after huge step count.
# Approach: Sample counts at target residue modulo tile period, verify stable quadratic differences before extrapolating.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import sys

PART = 2
g=Path("input.txt").read_text().splitlines()
h,w=len(g),len(g[0])
if any(len(row)!=w for row in g): raise ValueError("nonrectangular garden")
[(sx,sy)]=[(x,y) for y,row in enumerate(g) for x,c in enumerate(row) if c=="S"]
target=int(sys.argv[2]) if len(sys.argv)==3 and sys.argv[1]=="--steps" else (64 if PART==1 else 26501365)
if target<0 or len(sys.argv) not in (1,3) or len(sys.argv)==3 and sys.argv[1]!="--steps": raise ValueError("use --steps N")
dirs=((1,0),(-1,0),(0,1),(0,-1))
if PART==1:
    front={(sx,sy)}
    for _ in range(target):
        front={(x+dx,y+dy) for x,y in front for dx,dy in dirs
               if 0<=x+dx<w and 0<=y+dy<h and g[y+dy][x+dx]!="#"}
    print(len(front))
else:
    period=w
    periodic=(w==h and w%2==1 and (sx,sy)==(w//2,h//2))
    if target>512 and not periodic: raise ValueError("large extrapolation requires a centered odd square tile")
    if not any(g[(sy+dy)%h][(sx+dx)%w]!="#" for dx,dy in dirs):
        print(int(target==0))
        sys.exit()
    residue=target%period
    end=min(target,residue+20*period) if periodic else target
    side=2*end+3
    if side*side>35000000: raise ValueError("exact sampling would exceed the memory guard")
    offset=end+1
    center=offset*side+offset
    seen=bytearray(side*side);seen[center]=1
    front=[center]
    # A reachable point can spend spare even steps traversing an edge and back.
    parity=[1,0];samples=[];diffs=[];sides=set()
    for step in range(end+1):
        if step==target or not front:
            print(parity[target%2]);break
        if periodic and step%period==residue:
            samples.append(parity[step%2])
            if len(samples)>=3: diffs.append(samples[-1]-2*samples[-2]+samples[-3])
            # Require five identical differences, then two additional holdouts.
            if len(sides)==4 and len(diffs)>=7 and len(set(diffs[-7:]))==1:
                m=(target-step)//period
                print(samples[-1]+m*(samples[-1]-samples[-2])+diffs[-1]*m*(m+1)//2)
                break
        nxt=[]
        for i in front:
            y,x=divmod(i,side)
            if len(sides)<4:
                if x>=offset+2*w:sides.add("east")
                if x<=offset-2*w:sides.add("west")
                if y>=offset+2*h:sides.add("south")
                if y<=offset-2*h:sides.add("north")
            gx=(sx+x-offset)%w;gy=(sy+y-offset)%h
            row=g[gy]
            if not seen[i+1] and row[(gx+1)%w]!="#":seen[i+1]=1;nxt.append(i+1)
            if not seen[i-1] and row[(gx-1)%w]!="#":seen[i-1]=1;nxt.append(i-1)
            if not seen[i+side] and g[(gy+1)%h][gx]!="#":seen[i+side]=1;nxt.append(i+side)
            if not seen[i-side] and g[(gy-1)%h][gx]!="#":seen[i-side]=1;nxt.append(i-side)
        front=nxt;parity[(step+1)%2]+=len(front)
    else: raise ValueError("quadratic growth did not stabilize during verified sampling")
