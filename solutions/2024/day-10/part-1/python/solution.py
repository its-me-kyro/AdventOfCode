# 2024 Day 10 Part 1: Hoof It
# Original story: https://adventofcode.com/2024/day/10
# Problem: Sum distinct height-nine endpoints reachable from each zero.
# Approach: DP from height nine down, union reachable endpoint sets via +1 edges.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
from functools import cache

PART = 1
g = Path('input.txt').read_text().splitlines()
h, w = len(g), len(g[0])
assert all(len(s) == w and s.isascii() and s.isdigit() for s in g)

@cache
def trails(x, y):
    z = int(g[y][x])
    if z == 9:
        return frozenset({(x,y)}), 1
    peaks, ways = set(), 0
    for dx, dy in ((0,1),(1,0),(0,-1),(-1,0)):
        a,b = x+dx,y+dy
        if 0 <= a < w and 0 <= b < h and int(g[b][a]) == z+1:
            ends, count = trails(a,b)
            peaks.update(ends)
            ways += count
    return frozenset(peaks), ways

score = 0
for y, row in enumerate(g):
    for x, ch in enumerate(row):
        if ch == '0':
            ends, ways = trails(x,y)
            score += len(ends) if PART == 1 else ways
print(score)
