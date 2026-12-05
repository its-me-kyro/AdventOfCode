# 2023 Day 4 Part 1: Scratchcards
# Original story: https://adventofcode.com/2023/day/4
# Problem: Sum points from matching numbers.
# Approach: Intersect winning/owned sets; score 2^(matches-1) for positive matches.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART=1
text=Path("input.txt").read_text()
matches=[]
for line in text.splitlines():
 if not line.strip(): continue
 left,right=line.split(':',1)[1].split('|')
 matches.append(len(set(map(int,left.split())) & set(map(int,right.split()))))
if PART==1:
 print(sum(1<<(m-1) for m in matches if m))
else:
 copies=[1]*len(matches)
 for i,m in enumerate(matches):
  for j in range(i+1,min(len(copies),i+1+m)):
   copies[j]+=copies[i]
 print(sum(copies))
