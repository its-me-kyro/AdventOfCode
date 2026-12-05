# 2022 Day 6 Part 2: Tuning Trouble
# Original story: https://adventofcode.com/2022/day/6
# Problem: Find first fourteen distinct characters.
# Approach: Reuse window with length fourteen.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
s=Path('input.txt').read_text().strip()
n=4 if PART==1 else 14
last={}; begin=0
for i,c in enumerate(s):
    begin=max(begin,last.get(c,-1)+1);last[c]=i
    if i-begin+1>=n:
        print(i+1);break
else: print(-1)
