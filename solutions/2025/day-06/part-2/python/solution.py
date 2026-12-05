# 2025 Day 6 Part 2: Trash Compactor
# Original story: https://adventofcode.com/2025/day/6
# Problem: Read numbers vertically by individual character columns instead.
# Approach: Preserve original spaces; split blocks at blank columns and extract digits top-down per column, apply block operator.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 2
text = Path("input.txt").read_text()
from math import prod
rows=text.rstrip('\n\r').splitlines(); width=max(map(len,rows)); rows=[r.ljust(width) for r in rows]
ans=0;i=0
while i<width:
    if all(r[i]==' ' for r in rows): i+=1;continue
    j=i+1
    while j<width and any(r[j]!=' ' for r in rows):j+=1
    op=rows[-1][i:j].strip()
    if PART==1: nums=[int(r[i:j].strip()) for r in rows[:-1] if r[i:j].strip()]
    else: nums=[int(''.join(r[c] for r in rows[:-1]).strip().replace(' ','')) for c in range(i,j) if any(r[c].isdigit() for r in rows[:-1])]
    ans+=prod(nums) if op=='*' else sum(nums)
    i=j
print(ans)
