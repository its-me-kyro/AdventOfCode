# 2019 Day 24 Part 2: Planet of Discord
# Original story: https://adventofcode.com/2019/day/24
# Problem: Count bugs after 200 recursive minutes.
# Approach: Maintain sparse depth-indexed grids with cross-level adjacency and excluded center.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
from collections import defaultdict
import argparse

def next_flat(mask):
    out=0
    for y in range(5):
        for x in range(5):
            i=5*y+x
            n=sum(bool(mask&(1<<(5*b+a))) for a,b in ((x-1,y),(x+1,y),(x,y-1),(x,y+1)) if 0<=a<5 and 0<=b<5)
            if n==1 or n==2 and not mask&(1<<i):out|=1<<i
    return out

def adjacent(z,y,x):
    for dy,dx in ((-1,0),(1,0),(0,-1),(0,1)):
        a,b=y+dy,x+dx
        if a<0 or a==5 or b<0 or b==5:
            yield z-1,2+dy,2+dx
        elif (a,b)==(2,2):
            for j in range(5):
                yield (z+1,0 if dy==1 else 4,j) if dy else (z+1,j,0 if dx==1 else 4)
        else: yield z,a,b

def main():
    p=argparse.ArgumentParser();p.add_argument('--minutes',type=int,default=200)
    a=p.parse_args()
    if a.minutes<0:p.error('negative minutes')
    g=Path('input.txt').read_text().strip().splitlines()
    if len(g)!=5 or any(len(row)!=5 or set(row)-set('.#?') for row in g):
        raise ValueError('expected a 5x5 bug grid')
    bugs={(0,y,x) for y in range(5) for x in range(5) if g[y][x]=='#'}
    if PART==1:
        mask=sum(1<<(5*y+x) for _,y,x in bugs);seen=set()
        while mask not in seen:seen.add(mask);mask=next_flat(mask)
        print(mask);return
    bugs.discard((0,2,2))
    for _ in range(a.minutes):
        counts=defaultdict(int)
        for loc in bugs:
            for neighbor in adjacent(*loc):counts[neighbor]+=1
        bugs={p for p,n in counts.items() if n==1 or n==2 and p not in bugs}
    print(len(bugs))

if __name__=='__main__':main()
