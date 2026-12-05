# 2017 Day 11 Part 1: Hex Ed
# Original story: https://adventofcode.com/2017/day/11
# Problem: Find hex-grid distance after path.
# Approach: Track cube coordinates and use max absolute coordinate.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
steps = {"n":(0,1,-1),"ne":(1,0,-1),"se":(1,-1,0),"s":(0,-1,1),"sw":(-1,0,1),"nw":(-1,1,0)}
x = y = z = furthest = 0
data = Path("input.txt").read_text().strip()
for step in data.split(",") if data else ():
    dx,dy,dz = steps[step.strip()]
    x,y,z = x+dx,y+dy,z+dz
    furthest = max(furthest,abs(x),abs(y),abs(z))
print(max(abs(x),abs(y),abs(z)) if 1 == 1 else furthest)
