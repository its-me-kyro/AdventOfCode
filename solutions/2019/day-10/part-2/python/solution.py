# 2019 Day 10 Part 2: Monitoring Station
# Original story: https://adventofcode.com/2019/day/10
# Problem: Find 200th vaporized asteroid.
# Approach: Group by angle clockwise from up, sort by distance and remove nearest in rotations.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

LASER=True

from argparse import ArgumentParser
from collections import defaultdict, deque
from functools import cmp_to_key
from math import gcd
from pathlib import Path

parser=ArgumentParser()
parser.add_argument("--nth",type=int,default=200)
args=parser.parse_args()
if args.nth<1: parser.error("--nth must be positive")
rows=Path("input.txt").read_text().splitlines()
asteroids=[(x,y) for y,row in enumerate(rows) for x,c in enumerate(row) if c=="#"]
if not asteroids: raise ValueError("no asteroids")
def rays(origin):
    x,y=origin
    result=defaultdict(list)
    for a,b in asteroids:
        if (a,b)==origin: continue
        dx,dy=a-x,b-y
        g=gcd(dx,dy)
        result[(dx//g,dy//g)].append((g,a,b))
    return result
groups=max((rays(point) for point in asteroids),key=len)
if not LASER:
    print(len(groups))
else:
    def compare(a,b):
        # Transform up to +x; ascending counterclockwise polar order in
        # transformed coordinates corresponds to clockwise order on the map.
        x,y=-a[1],a[0]
        u,v=-b[1],b[0]
        half=lambda q,r: 0 if r>0 or (r==0 and q>=0) else 1
        ha,hb=half(x,y),half(u,v)
        if ha!=hb: return ha-hb
        cross=x*v-y*u
        return (cross<0)-(cross>0)
    order=sorted(groups,key=cmp_to_key(compare))
    for ray in order: groups[ray]=deque(sorted(groups[ray]))
    remaining=args.nth
    if remaining>=len(asteroids): raise ValueError("fewer asteroids than requested")
    while True:
        for ray in order:
            if not groups[ray]: continue
            _,x,y=groups[ray].popleft()
            remaining-=1
            if remaining==0:
                print(100*x+y)
                raise SystemExit
