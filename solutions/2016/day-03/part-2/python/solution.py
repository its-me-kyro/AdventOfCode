# 2016 Day 3 Part 2: Squares With Three Sides
# Original story: https://adventofcode.com/2016/day/3
# Problem: Interpret triangles vertically in groups of three rows.
# Approach: Transpose each three-row block and apply the triangle test.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 2
text = Path("input.txt").read_text().strip()
a=[list(map(int,line.split())) for line in text.splitlines()]
def valid(t):
    x,y,z=sorted(t);return x+y>z
if PART==2:a=[t for i in range(0,len(a),3) for t in zip(*a[i:i+3])]
print(sum(map(valid,a)))
