# 2023 Day 14 Part 2: Parabolic Reflector Dish
# Original story: https://adventofcode.com/2023/day/14
# Problem: Find load after billion spin cycles.
# Approach: Simulate N/W/S/E tilts, detect repeated grid and skip periods.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path

PART=2
g=[list(row) for row in Path('input.txt').read_text().splitlines()]
h,w=len(g),len(g[0])
def tilt(vertical,rev):
    lines,span=(w,h) if vertical else (h,w)
    step=-1 if rev else 1
    first=span-1 if rev else 0
    for line in range(lines):
        store=first
        for pos in range(first,-1 if rev else span,step):
            y,x=(pos,line) if vertical else (line,pos)
            if g[y][x]=='#':
                store=pos+step
            elif g[y][x]=='O':
                m,n=(store,line) if vertical else (line,store)
                if pos!=store:
                    g[y][x]='.'
                    g[m][n]='O'
                store+=step
if PART==1:
    tilt(True,False)
else:
    length=1_000_000_000
    cycle=0
    states={}
    while cycle<length:
        key=tuple(map(''.join,g))
        if key in states:
            period=cycle-states[key]
            skip=(length-cycle)//period
            if skip:
                cycle+=skip*period
                continue
        else:
            states[key]=cycle
        for vertical,reverse in ((True,False),(False,False),(True,True),(False,True)):
            tilt(vertical,reverse)
        cycle+=1
print(sum((h-y)*row.count('O') for y,row in enumerate(g)))
