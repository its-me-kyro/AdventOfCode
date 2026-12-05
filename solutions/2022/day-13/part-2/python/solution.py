# 2022 Day 13 Part 2: Distress Signal
# Original story: https://adventofcode.com/2022/day/13
# Problem: Find product of divider packet indices after sorting.
# Approach: Sort all packets with same comparator and locate inserted dividers by identity.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from functools import cmp_to_key
from pathlib import Path
import json
PART = 2
packets = [json.loads(r) for r in Path("input.txt").read_text().splitlines() if r.strip()]
def compare(a,b):
    if isinstance(a,int) and isinstance(b,int):
        return (a>b)-(a<b)
    if isinstance(a,int): a = [a]
    if isinstance(b,int): b = [b]
    for x,y in zip(a,b):
        c = compare(x,y)
        if c: return c
    return (len(a)>len(b))-(len(a)<len(b))
if PART == 1:
    if len(packets)%2: raise ValueError("missing paired packet")
    print(sum(i//2+1 for i in range(0,len(packets),2) if compare(*packets[i:i+2]) < 0))
else:
    first, second = [[2]], [[6]]
    packets.extend((first, second))
    packets.sort(key=cmp_to_key(compare))
    answer = 1
    for i,p in enumerate(packets,1):
        if p is first or p is second: answer *= i
    print(answer)
