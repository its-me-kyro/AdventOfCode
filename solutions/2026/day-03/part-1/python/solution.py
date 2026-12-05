# 2026 Day 3 Part 1: Foggy Forest
# Original story: https://adventofcode.com/2026/day/3
# Problem: Count axis-aligned squares whose corners are trees.
# Approach: For each top/bottom row pair, use row distance as side length and test four corners with sets.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 1
text = Path("input.txt").read_text().strip()
from itertools import combinations
g=text.splitlines();points={(x,y) for y,row in enumerate(g) for x,c in enumerate(row) if c=='#'};ans=0
if PART==1:
    for x,y in points:
        for d in range(1,min(len(g)-y,len(g[y])-x)):
            ans+=(x+d,y) in points and (x,y+d) in points and (x+d,y+d) in points
else:
    for (x,y),(u,v) in combinations(points,2):
        a,b=x+u-v+y,y+v+u-x;c,d=x+u+v-y,y+v-u+x
        if (a|b|c|d)&1:continue
        ans+=(a//2,b//2) in points and (c//2,d//2) in points
    ans//=2
print(ans)
