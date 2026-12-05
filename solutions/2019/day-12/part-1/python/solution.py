# 2019 Day 12 Part 1: The N-Body Problem
# Original story: https://adventofcode.com/2019/day/12
# Problem: Compute total energy after 1000 steps.
# Approach: Apply pairwise gravity then position updates, sum potential*kinetic energy.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import re,sys,math
part=1
pos=[list(map(int,re.findall(r'-?\d+',s))) for s in Path('input.txt').read_text().splitlines() if s.strip()]
def tick(x,v):
    for i in range(len(x)):
        for j in range(i):
            g=(x[j]>x[i])-(x[j]<x[i]);v[i]+=g;v[j]-=g
    for i in range(len(x)):x[i]+=v[i]
def period(x):
    start=x[:];v=[0]*len(x);n=0
    while True:
        tick(x,v);n+=1
        if x==start and not any(v):return n
axes=[list(a) for a in zip(*pos)]
if part==2:print(math.lcm(*(period(a) for a in axes)))
else:
    vs=[[0]*len(pos) for _ in axes]
    for _ in range(int(sys.argv[2]) if len(sys.argv)>1 else 1000):
        for x,v in zip(axes,vs):tick(x,v)
    print(sum(sum(map(abs,p))*sum(map(abs,v)) for p,v in zip(zip(*axes),zip(*vs))))
