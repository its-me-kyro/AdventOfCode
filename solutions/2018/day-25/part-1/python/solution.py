# 2018 Day 25 Part 1: Four-Dimensional Adventure
# Original story: https://adventofcode.com/2018/day/25
# Problem: Count constellations of 4D points.
# Approach: Union pairs with Manhattan distance at most three, count roots.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 1
text=Path("input.txt").read_text()
from itertools import combinations
points=[tuple(map(int,line.split(','))) for line in text.splitlines() if line.strip()]
parent=list(range(len(points)))
def root(i):
    while i!=parent[i]:
        parent[i]=parent[parent[i]];i=parent[i]
    return i
for i,j in combinations(range(len(points)),2):
    if sum(abs(a-b) for a,b in zip(points[i],points[j]))<=3:parent[root(i)]=root(j)
print(len({root(i) for i in range(len(points))}))
