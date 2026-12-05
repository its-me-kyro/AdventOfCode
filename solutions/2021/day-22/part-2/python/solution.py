# 2021 Day 22 Part 2: Reactor Reboot
# Original story: https://adventofcode.com/2021/day/22
# Problem: Count active volume for full coordinates.
# Approach: Subtract intersections by splitting each existing cuboid into disjoint slabs; add new on cuboids and sum inclusive volumes.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import re

PART = 2
pattern = re.compile(r'(on|off) x=(-?\d+)\.\.(-?\d+),y=(-?\d+)\.\.(-?\d+),z=(-?\d+)\.\.(-?\d+)')

def subtract(box, cutter):
    overlap = tuple((max(a,c),min(b,d)) for (a,b),(c,d) in zip(box,cutter))
    if any(a>b for a,b in overlap):
        yield box
        return
    middle = list(box)
    for i,(a,b) in enumerate(overlap):
        lo,hi = middle[i]
        if lo<a:
            piece=middle.copy();piece[i]=(lo,a-1);yield tuple(piece)
        if b<hi:
            piece=middle.copy();piece[i]=(b+1,hi);yield tuple(piece)
        middle[i]=(a,b)

on = []
for line in Path('input.txt').read_text().splitlines():
    if not line.strip():
        continue
    match=pattern.fullmatch(line.strip())
    if not match:
        raise ValueError('invalid reactor instruction')
    values=list(map(int,match.groups()[1:]))
    box=tuple(zip(values[::2],values[1::2]))
    if any(a>b for a,b in box):
        raise ValueError('reversed interval')
    if PART==1:
        box=tuple((max(a,-50),min(b,50)) for a,b in box)
        if any(a>b for a,b in box):
            continue
    on=[piece for current in on for piece in subtract(current,box)]
    if match[1]=='on':
        on.append(box)
print(sum((x1-x0+1)*(y1-y0+1)*(z1-z0+1) for ((x0,x1),(y0,y1),(z0,z1)) in on))
