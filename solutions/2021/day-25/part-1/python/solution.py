# 2021 Day 25 Part 1: Sea Cucumber
# Original story: https://adventofcode.com/2021/day/25
# Problem: Find first step with no movement.
# Approach: Simulate east moves synchronously then south moves, wrapping boundaries.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
g=Path('input.txt').read_text().strip().splitlines()
if not g or any(len(r)!=len(g[0]) or set(r)-set('.>v') for r in g):raise ValueError('bad grid')
h,w=len(g),len(g[0])
east={(y,x) for y,r in enumerate(g) for x,c in enumerate(r) if c=='>'}
south={(y,x) for y,r in enumerate(g) for x,c in enumerate(r) if c=='v'}
step=0
while True:
    step+=1; occ=east|south
    e={(y,(x+1)%w) if (y,(x+1)%w) not in occ else (y,x) for y,x in east}
    occ=e|south
    s={((y+1)%h,x) if ((y+1)%h,x) not in occ else (y,x) for y,x in south}
    if e==east and s==south:
        print(step);break
    east,south=e,s
