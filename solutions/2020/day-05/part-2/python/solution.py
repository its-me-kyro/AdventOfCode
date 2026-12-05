# 2020 Day 5 Part 2: Binary Boarding
# Original story: https://adventofcode.com/2020/day/5
# Problem: Find missing seat with neighbors present.
# Approach: Sort IDs and find gap of two.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
ids=sorted(int(s.translate(str.maketrans('FBLR','0101')),2) for s in text.splitlines())
print(next(a+1 for a,b in zip(ids,ids[1:]) if b-a==2))
