# 2025 Day 7 Part 1: Laboratories
# Original story: https://adventofcode.com/2025/day/7
# Problem: Count beam splits through tachyon manifold.
# Approach: Track reachable beam columns row by row; at splitter branch left/right and count split once per reached splitter.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 1
text = Path("input.txt").read_text()
from collections import defaultdict
rows=text.splitlines(); start=rows[0].index('S'); beam={start:1}; splits=0;finished=0
for row in rows[1:]:
    nxt=defaultdict(int)
    for c,n in beam.items():
        if not 0<=c<len(row):finished+=n;continue
        if row[c]=='^':
            splits+=1
            for k in (c-1,c+1):
                if 0<=k<len(row):nxt[k]+=n
                else:finished+=n
        else:nxt[c]+=n
    beam=nxt
print(splits if PART==1 else sum(beam.values())+finished)
