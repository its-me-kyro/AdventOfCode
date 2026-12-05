# 2023 Day 9 Part 1: Mirage Maintenance
# Original story: https://adventofcode.com/2023/day/9
# Problem: Sum extrapolated next sequence values.
# Approach: Build finite difference rows until zero, sum last values upward.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART=1
text=Path("input.txt").read_text()
ans=0
for line in text.splitlines():
 a=[int(x) for x in line.split()]
 if not a: continue
 boundary=[]
 while a:
  boundary.append(a[-1] if PART==1 else a[0])
  if not any(a):break
  a=[y-x for x,y in zip(a,a[1:])]
 extrap=0
 for x in reversed(boundary):extrap=x+extrap if PART==1 else x-extrap
 ans+=extrap
print(ans)
