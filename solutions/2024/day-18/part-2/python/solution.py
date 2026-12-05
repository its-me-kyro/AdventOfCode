# 2024 Day 18 Part 2: RAM Run
# Original story: https://adventofcode.com/2024/day/18
# Problem: Find first byte disconnecting target.
# Approach: Binary search monotone reachable prefix length using BFS or reverse union-find.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
from collections import deque
import argparse
parser=argparse.ArgumentParser()
parser.add_argument("--size",type=int,default=71)
parser.add_argument("--bytes",type=int,default=1024)
args=parser.parse_args()
n=args.size
if n<1 or args.bytes<0: raise ValueError("invalid grid size or byte count")
points=[tuple(map(int,line.split(","))) for line in Path("input.txt").read_text().splitlines() if line.strip()]
if any(not (0<=x<n and 0<=y<n) for x,y in points): raise ValueError("byte outside grid")
def shortest(k):
    blocked={y*n+x for x,y in points[:k]}
    goal=n*n-1
    if 0 in blocked or goal in blocked: return -1
    q=deque([(0,0)])
    seen={0}
    while q:
        p,d=q.popleft()
        if p==goal:return d
        x,y=p%n,p//n
        for v in ([p-1] if x else [])+([p+1] if x+1<n else [])+([p-n] if y else [])+([p+n] if y+1<n else []):
            if v not in blocked and v not in seen:
                seen.add(v);q.append((v,d+1))
    return -1
if PART==1:
    print(shortest(args.bytes))
elif shortest(len(points))!=-1:
    print("none")
else:
    lo,hi=0,len(points)
    while hi-lo>1:
        mid=(lo+hi)//2
        if shortest(mid)==-1:hi=mid
        else:lo=mid
    print(",".join(map(str,points[hi-1])))
