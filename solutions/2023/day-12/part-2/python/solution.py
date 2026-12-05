# 2023 Day 12 Part 2: Hot Springs
# Original story: https://adventofcode.com/2023/day/12
# Problem: Repeat record and groups five times.
# Approach: Expand pattern with question mark separators and reuse DP.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from collections import defaultdict
from pathlib import Path

PART=2
def count(row, groups):
    states={(0,0):1}
    for c in row+'.':
        nxt=defaultdict(int)
        for (i,run),n in states.items():
            if c!='#':
                if run==0:
                    nxt[i,0]+=n
                elif i<len(groups) and run==groups[i]:
                    nxt[i+1,0]+=n
            if c!='.' and i<len(groups) and run<groups[i]:
                nxt[i,run+1]+=n
        states=nxt
    return states.get((len(groups),0),0)
answer=0
for line in Path('input.txt').read_text().splitlines():
    if not line.strip():continue
    row,nums=line.split()
    groups=list(map(int,nums.split(',')))
    if PART==2:
        row='?'.join([row]*5)
        groups*=5
    answer+=count(row,groups)
print(answer)
