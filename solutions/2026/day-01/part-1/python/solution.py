# 2026 Day 1 Part 1: Dusty Shed
# Original story: https://adventofcode.com/2026/day/1
# Problem: Find product of the three most frequent container IDs.
# Approach: Build frequency map, sort IDs by descending frequency and multiply first three IDs.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 1
text = Path("input.txt").read_text().strip()
from collections import Counter
from math import prod
c=Counter(map(int,text.split()));print(prod(sorted(c,key=c.get,reverse=PART==1)[:3]))
