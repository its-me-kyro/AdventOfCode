# 2021 Day 17 Part 1: Trick Shot
# Original story: https://adventofcode.com/2021/day/17
# Problem: Find maximum height of trajectory hitting target.
# Approach: Enumerate bounded velocities or use triangular height for negative target y.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import re

PART = 1
a,b,c,d = map(int,re.findall(r'-?\d+',Path('input.txt').read_text()))
xmin,xmax = sorted((a,b))
ymin,ymax = sorted((c,d))
if ymax >= 0:
    raise ValueError('This solver requires the official below-origin target domain')
count = 0
highest = 0
for vx0 in range(min(0,xmin),max(0,xmax)+1):
    for vy0 in range(ymin,-ymin):
        x=y=0; vx,vy=vx0,vy0
        while True:
            x+=vx;y+=vy;vx-=(vx>0)-(vx<0);vy-=1
            if xmin<=x<=xmax and ymin<=y<=ymax:
                count+=1
                highest=max(highest, vy0*(vy0+1)//2 if vy0>0 else 0)
                break
            if y<ymin and vy<=0 or x<xmin and vx<=0 or x>xmax and vx>=0:
                break
print(highest if PART==1 else count)
