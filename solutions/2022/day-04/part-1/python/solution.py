# 2022 Day 4 Part 1: Camp Cleanup
# Original story: https://adventofcode.com/2022/day/4
# Problem: Count fully contained assignment intervals.
# Approach: Compare endpoints for either containment direction.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
import re
from pathlib import Path
ans=0
for line in Path('input.txt').read_text().splitlines():
    if not line.strip(): continue
    m=re.fullmatch(r'\s*(\d+)-(\d+),(\d+)-(\d+)\s*',line)
    if not m: raise ValueError('Invalid interval pair')
    a,b,c,d=map(int,m.groups())
    if a>b or c>d: raise ValueError('Reversed interval')
    ans+=((a<=c and d<=b) or (c<=a and b<=d)) if PART==1 else max(a,c)<=min(b,d)
print(ans)
