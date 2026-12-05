# 2017 Day 2 Part 2: Corruption Checksum
# Original story: https://adventofcode.com/2017/day/2
# Problem: Sum each row's evenly divisible pair quotient.
# Approach: Test distinct pairs in descending magnitude and add the exact quotient.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 2
text = Path("input.txt").read_text().strip()
rows=[list(map(int,line.split())) for line in text.splitlines()]
if PART==1:print(sum(max(r)-min(r) for r in rows))
else:print(sum(next(a//b for i,a in enumerate(r) for j,b in enumerate(r) if i!=j and b and a%b==0) for r in rows))
