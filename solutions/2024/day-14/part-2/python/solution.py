# 2024 Day 14 Part 2: Restroom Redoubt
# Original story: https://adventofcode.com/2024/day/14
# Problem: Find time of displayed tree pattern.
# Approach: Search one lcm(width,height) period, score compactness/adjacency and inspect candidate rendering.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
from math import prod,gcd,lcm
import argparse,re
PART=2
p=argparse.ArgumentParser()
p.add_argument('--width',type=int,default=101)
p.add_argument('--height',type=int,default=103)
p.add_argument('--seconds',type=int,default=100)
p.add_argument('--at',type=int)
p.add_argument('--raster',action='store_true')
o=p.parse_args();w,h=o.width,o.height
if not(1<=w<=999 and 1<=h<=999 and w%2 and h%2) or min(o.seconds, o.at if o.at is not None else 0)<0:
    p.error('use positive odd dimensions up to 999 and nonnegative times')
robots=[]
for ln in Path('input.txt').read_text().splitlines():
    if not ln.strip():continue
    m=re.fullmatch(r'\s*p=(-?\d+),(-?\d+)\s+v=(-?\d+),(-?\d+)\s*',ln)
    if m is None:raise ValueError('invalid robot')
    x,y,u,v=map(int,m.groups());robots.append((x%w,y%h,u%w,v%h))
if not robots:raise ValueError('no robots')
def points(t):
    return [((x+u*(t%w))%w,(y+v*(t%h))%h) for x,y,u,v in robots]
def raster(t):
    occupied=set(points(t))
    return '\n'.join(''.join('#' if (x,y) in occupied else '.' for x in range(w)) for y in range(h))
if PART==1:
    q=[0]*4
    for x,y in points(o.seconds):
        if x!=w//2 and y!=h//2:q[(x>w//2) + 2*(y>h//2)]+=1
    print(prod(q))
    raise SystemExit
def axis(period,limit,which):
    vals=[]
    for t in range(period):
        hist=[0]*limit
        for r in robots:hist[(r[which]+r[which+2]*t)%limit]+=1
        count=weighted=total=0
        for x,n in enumerate(hist):
            total+=n*(x*count-weighted);count+=n;weighted+=n*x
        vals.append(total)
    return vals

if o.at is not None:
    if not o.raster:p.error('--at is a raster diagnostic and requires --raster')
    print(raster(o.at))
else:
    px=lcm(*(w//gcd(w,r[2]) for r in robots))
    py=lcm(*(h//gcd(h,r[3]) for r in robots))
    horizontal,vertical=axis(px,w,0),axis(py,h,1)
    minimum=None;tied=0;answer=0
    for t in range(lcm(px,py)):
        score=horizontal[t%px]+vertical[t%py]
        if minimum is None or score<minimum:
            minimum=score;answer=t;tied=1
        elif score==minimum:tied+=1
    if tied!=1:
        raise ValueError('More than one compact frame; inspect individual frames with --at TIME --raster')
    print(raster(answer) if o.raster else answer)
