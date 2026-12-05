# 2020 Day 17 Part 1: Conway Cubes
# Original story: https://adventofcode.com/2020/day/17
# Problem: Count active cells after six 3D cycles.
# Approach: Count sparse neighbor frequencies and apply survival/birth rules.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
from itertools import product
from collections import Counter
def solve(dim):
    active={(x,y)+(0,)*(dim-2) for y,row in enumerate(text.splitlines()) for x,c in enumerate(row) if c=='#'}
    offsets=[d for d in product((-1,0,1),repeat=dim) if any(d)]
    for _ in range(6):
        counts=Counter(tuple(a+b for a,b in zip(p,d)) for p in active for d in offsets)
        active={p for p,n in counts.items() if n==3 or n==2 and p in active}
    return len(active)
print(solve(3))
