# 2024 Day 4 Part 1: Ceres Search
# Original story: https://adventofcode.com/2024/day/4
# Problem: Count XMAS occurrences in eight grid directions.
# Approach: For each starting cell check four letters along each direction within bounds.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
from pathlib import Path
g=Path("input.txt").read_text().strip().splitlines()
h,w=len(g),len(g[0])
dirs=[(dy,dx) for dy in (-1,0,1) for dx in (-1,0,1) if dx or dy]
if PART==1:
    answer=sum(all(0<=y+i*dy<h and 0<=x+i*dx<w and g[y+i*dy][x+i*dx]==c for i,c in enumerate("XMAS"))
           for y in range(h) for x in range(w) if g[y][x]=='X' for dy,dx in dirs)
else:
    answer=sum(g[y][x]=='A' and {g[y-1][x-1],g[y+1][x+1]}=={'M','S'}
               and {g[y-1][x+1],g[y+1][x-1]}=={'M','S'} for y in range(1,h-1) for x in range(1,w-1))
print(answer)
