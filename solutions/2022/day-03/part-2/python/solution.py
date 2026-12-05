# 2022 Day 3 Part 2: Rucksack Reorganization
# Original story: https://adventofcode.com/2022/day/3
# Problem: Find shared badge per group of three.
# Approach: Intersect all three sets and sum priorities.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 2
text = Path("input.txt").read_text().strip()
a=text.splitlines();score=lambda c:ord(c)-ord('a')+1 if c.islower() else ord(c)-ord('A')+27
if PART==1:groups=[(s[:len(s)//2],s[len(s)//2:]) for s in a]
else:groups=[a[i:i+3] for i in range(0,len(a),3)]
print(sum(score(next(iter(set.intersection(*(set(s) for s in g))))) for g in groups))
