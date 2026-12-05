# 2020 Day 13 Part 2: Shuttle Search
# Original story: https://adventofcode.com/2020/day/13
# Problem: Find timestamp meeting offset congruences.
# Approach: Incrementally combine t=-offset mod bus using CRT and LCM.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
from math import gcd
a,b=text.splitlines(); t=int(a); buses=[(i,int(x)) for i,x in enumerate(b.split(',')) if x!='x']
t=0; step=1
for i,b in buses:
    g=gcd(step,b)
    if (t+i)%g: raise ValueError('Inconsistent bus constraints')
    while (t+i)%b:t+=step
    step=step//g*b
print(t)
