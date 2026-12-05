# 2023 Day 18 Part 2: Lavaduct Lagoon
# Original story: https://adventofcode.com/2023/day/18
# Problem: Decode lengths/directions from hex color.
# Approach: Parse encoded instructions and apply same polygon calculation with large ints.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path

deltas = {"R":(1,0),"D":(0,1),"L":(-1,0),"U":(0,-1)}
x = y = cross = boundary = 0
for line in Path("input.txt").read_text().splitlines():
    if not line.strip(): continue
    d, amount, color = line.split()
    if PART == 2:
        code = color.removeprefix("(#").removesuffix(")")
        d, amount = "RDLU"[int(code[-1])], int(code[:-1], 16)
    else:
        amount = int(amount)
    if amount < 0: raise ValueError("negative length")
    dx,dy = deltas[d]
    a,b = x+dx*amount, y+dy*amount
    cross += x*b-y*a
    boundary += amount
    x,y = a,b
if (x,y) != (0,0): raise ValueError("open trench")
print((abs(cross) + boundary)//2 + 1)
