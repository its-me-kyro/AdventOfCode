# 2017 Day 24 Part 1: Electromagnetic Moat
# Original story: https://adventofcode.com/2017/day/24
# Problem: Find strongest bridge from port zero.
# Approach: DFS unused indexed components matching open port, accumulating strength.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from functools import lru_cache
from pathlib import Path

PART = 1
pieces=[tuple(map(int,line.split('/'))) for line in Path('input.txt').read_text().splitlines() if line.strip()]
by_port={}
for i,(a,b) in enumerate(pieces):
    by_port.setdefault(a,[]).append((b,i))
    if a!=b:by_port.setdefault(b,[]).append((a,i))

@lru_cache(None)
def search(port, used):
    strength=0
    longest=(0,0)
    equivalent=set()
    for other,i in by_port.get(port,[]):
        mask=1<<i
        if used&mask or other in equivalent:continue
        equivalent.add(other)
        s,(length,weighted)=search(other,used|mask)
        cost=port+other
        strength=max(strength,cost+s)
        longest=max(longest,(length+1,weighted+cost))
    return strength,longest

strongest,longest=search(0,0)
print(strongest if PART==1 else longest[1])
