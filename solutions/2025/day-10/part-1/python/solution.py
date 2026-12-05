# 2025 Day 10 Part 1: Factory
# Original story: https://adventofcode.com/2025/day/10
# Problem: Find minimum button presses to match target light states.
# Approach: Encode buttons as XOR bitmasks; BFS states or enumerate parity subsets to minimize presses.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 1
text = Path("input.txt").read_text()
import re
from functools import lru_cache
answer=0
for line in text.splitlines():
    if not line.strip():continue
    lamps=re.search(r'\[([^]]+)\]',line).group(1);target=tuple(map(int,re.search(r'\{([^}]+)\}',line).group(1).split(',')))
    buttons=[tuple(map(int,s.split(','))) for s in re.findall(r'\(([^)]+)\)',line)];n=len(target);groups={}
    # Every nonnegative count vector can be decomposed into odd presses and twice a smaller vector.
    for mask in range(1<<len(buttons)):
        count=[0]*n;used=mask.bit_count()
        for i,b in enumerate(buttons):
            if mask>>i&1:
                for j in b:count[j]+=1
        parity=sum((v%2)<<j for j,v in enumerate(count));groups.setdefault(parity,[]).append((tuple(count),used))
    if PART==1:
        key=sum((ch=='#')<<j for j,ch in enumerate(lamps));answer+=min(v for _,v in groups[key]);continue
    @lru_cache(None)
    def solve(t):
        if not any(t):return 0
        key=sum((v%2)<<j for j,v in enumerate(t));best=float('inf')
        for count,cost in groups.get(key,[]):
            if all(a<=b for a,b in zip(count,t)):
                nxt=tuple((b-a)//2 for a,b in zip(count,t));best=min(best,cost+2*solve(nxt))
        return best
    value=solve(target)
    if value==float('inf'):raise ValueError('No valid press counts')
    answer+=value
print(answer)
