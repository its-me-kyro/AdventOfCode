# 2018 Day 2 Part 2: Inventory Management System
# Original story: https://adventofcode.com/2018/day/2
# Problem: Find common letters of IDs differing at one position.
# Approach: Index strings with one position removed, or compare Hamming distance one.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 2
text = Path("input.txt").read_text().strip()
from collections import Counter
from itertools import combinations
ids=text.splitlines()
if PART==1:
    counts=[set(Counter(x).values()) for x in ids];print(sum(2 in x for x in counts)*sum(3 in x for x in counts))
else:
    for a,b in combinations(ids,2):
        if len(a)==len(b) and sum(x!=y for x,y in zip(a,b))==1:print(''.join(x for x,y in zip(a,b) if x==y));break
