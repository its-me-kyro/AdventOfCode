# 2017 Day 13 Part 2: Packet Scanners
# Original story: https://adventofcode.com/2017/day/13
# Problem: Find smallest safe delay.
# Approach: Test delay against modular forbidden residues; accelerate with residue sieving if needed.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from collections import defaultdict
from math import lcm
from pathlib import Path

layers = [tuple(map(int, line.split(":"))) for line in
          Path("input.txt").read_text().splitlines() if line.strip()]

def smallest_safe_delay():
    constraints = defaultdict(set)
    for depth, radius in layers:
        if radius == 1:
            return -1
        period = 2*(radius-1)
        constraints[period].add(-depth % period)
    if any(len(bad) == period for period,bad in constraints.items()):
        return -1
    wheel, residues, other = 1, [0], []
    for period, bad in sorted(constraints.items()):
        step = lcm(period,wheel)
        if step > 1_000_000:
            other.append((period,bad))
            continue
        residues = [base+r for base in range(0,step,wheel) for r in residues
                    if (base+r)%period not in bad]
        if not residues:
            return -1
        wheel = step
    repeat = lcm(wheel, *(p for p,_ in other))
    for base in range(0,repeat,wheel):
        for offset in residues:
            d = base+offset
            if all(d % period not in bad for period,bad in other):
                return d
    return -1

if 2 == 1:
    print(sum(d*r for d,r in layers if r==1 or d%(2*(r-1))==0))
else:
    print(smallest_safe_delay())
