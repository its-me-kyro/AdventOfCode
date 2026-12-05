# 2018 Day 3 Part 1: No Matter How You Slice It
# Original story: https://adventofcode.com/2018/day/3
# Problem: Count overlapping fabric squares.
# Approach: Increment grid coverage for each rectangle.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 1
text = Path("input.txt").read_text().strip()
import re
from collections import Counter
claims=[list(map(int,re.findall(r'\d+',l))) for l in text.splitlines()]
counts=Counter((i,j) for _,x,y,w,h in claims for i in range(x,x+w) for j in range(y,y+h))
if PART==1:print(sum(v>1 for v in counts.values()))
else:print(next(k for k,x,y,w,h in claims if all(counts[i,j]==1 for i in range(x,x+w) for j in range(y,y+h))))
