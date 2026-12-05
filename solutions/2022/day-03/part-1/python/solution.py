# 2022 Day 3 Part 1: Rucksack Reorganization
# Original story: https://adventofcode.com/2022/day/3
# Problem: Sum priority of common item between halves.
# Approach: Intersect character sets of each half and map a–z/A–Z to 1–52.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 1
text = Path("input.txt").read_text().strip()
a=text.splitlines();score=lambda c:ord(c)-ord('a')+1 if c.islower() else ord(c)-ord('A')+27
if PART==1:groups=[(s[:len(s)//2],s[len(s)//2:]) for s in a]
else:groups=[a[i:i+3] for i in range(0,len(a),3)]
print(sum(score(next(iter(set.intersection(*(set(s) for s in g))))) for g in groups))
