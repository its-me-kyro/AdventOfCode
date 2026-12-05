# 2022 Day 15 Part 1: Beacon Exclusion Zone
# Original story: https://adventofcode.com/2022/day/15
# Problem: Count covered positions on target row excluding known beacons.
# Approach: Intersect each Manhattan diamond with row, merge intervals and subtract known beacon positions.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import re, argparse

def intervals(sensors, y):
    for x, sy, radius, _, _ in sensors:
        reach = radius - abs(y-sy)
        if reach >= 0:
            yield x-reach, x+reach

def solve(sensors, row, limit):
    if 1 == 1:
        ends = []
        for lo, hi in sorted(intervals(sensors, row)):
            if ends and lo <= ends[-1][1]+1:
                ends[-1] = (ends[-1][0], max(hi, ends[-1][1]))
            else:
                ends.append((lo,hi))
        beacons = {bx for _,_,_,bx,by in sensors if by == row}
        return sum(b-a+1 for a,b in ends)-sum(any(a<=x<=b for a,b in ends) for x in beacons)
    y = 0
    while y <= limit:
        end, slack = None, limit
        for lo, hi in sorted(intervals(sensors, y)):
            if hi < 0 or (end is not None and hi <= end):
                continue
            if end is None:
                if lo > 0:
                    break
                slack = min(slack, -lo)
            else:
                if lo > end+1:
                    break
                slack = min(slack, (end+1-lo)//2)
            end = hi
            if hi >= limit:
                break
        missing = 0 if end is None else end+1
        if missing <= limit:
            return missing*4000000+y
        # The same chain covers the next slack rows: endpoints move at
        # most one step, so a join can lose at most two cells of margin.
        y += min(slack,end-limit)+1
    raise ValueError("no uncovered point")

p=argparse.ArgumentParser()
p.add_argument('--row',type=int,default=2000000)
p.add_argument('--limit',type=int,default=4000000)
a=p.parse_args()
s=[]
for line in Path("input.txt").read_text().splitlines():
    if line.strip():
        x,y,bx,by=map(int,re.findall(r'-?\d+',line))
        s.append((x,y,abs(x-bx)+abs(y-by),bx,by))
print(solve(s,a.row,a.limit))
