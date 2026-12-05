# 2020 Day 14 Part 1: Docking Data
# Original story: https://adventofcode.com/2020/day/14
# Problem: Sum memory after applying mask to values.
# Approach: Precompute AND/OR masks, write each masked value to address.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
import re
mem={}
for line in text.splitlines():
    if line.startswith('mask'):
        mask=line.split(' = ')[1]; a=int(mask.replace('X','1'),2); b=int(mask.replace('X','0'),2)
    else:
        addr,v=map(int,re.findall(r'\d+',line));mem[addr]=(v&a)|b
print(sum(mem.values()))
