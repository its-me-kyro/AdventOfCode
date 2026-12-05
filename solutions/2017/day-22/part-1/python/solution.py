# 2017 Day 22 Part 1: Sporifica Virus
# Original story: https://adventofcode.com/2017/day/22
# Problem: Count infections in 10000 bursts.
# Approach: Use sparse infected set, turn left/right by state, flip and move.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

import argparse
from pathlib import Path

PART = 1
cli=argparse.ArgumentParser()
cli.add_argument('--bursts', type=int, default=10000 if PART==1 else 10000000)
bursts=cli.parse_args().bursts
if bursts<0:raise ValueError('negative bursts')
g=Path('input.txt').read_text().strip().splitlines()
stride=2*(bursts+len(g[0]))+1
cells={(y-len(g)//2)*stride+x-len(row)//2:2 for y,row in enumerate(g) for x,c in enumerate(row) if c=='#'}
turn=(3,0,1,2)
nxt=(2,0,0,0) if PART==1 else (1,2,3,0)
velocity=(-stride,1,stride,-1)
pos=heading=total=0
for _ in range(bursts):
    state=cells.get(pos,0)
    heading=(heading+turn[state])%4
    value=nxt[state]
    if value:
        cells[pos]=value
        total+=value==2
    else:
        cells.pop(pos,None)
    pos+=velocity[heading]
print(total)
