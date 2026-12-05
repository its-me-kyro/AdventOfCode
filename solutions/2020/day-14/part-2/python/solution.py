# 2020 Day 14 Part 2: Docking Data
# Original story: https://adventofcode.com/2020/day/14
# Problem: Apply floating mask to addresses.
# Approach: Expand floating bits into addresses; overwrite values and sum final memory.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
import re
mem={}
for line in text.splitlines():
    if line.startswith('mask'):
        mask=line.split(' = ')[1]; floating=[i for i,c in enumerate(mask[::-1]) if c=='X']; ones=int(mask.replace('X','0'),2); clear=sum(1<<i for i in floating)
    else:
        addr,v=map(int,re.findall(r'\d+',line)); addresses=[(addr|ones)&~clear]
        for i in floating: addresses += [a|(1<<i) for a in addresses]
        for a in addresses:mem[a]=v
print(sum(mem.values()))
