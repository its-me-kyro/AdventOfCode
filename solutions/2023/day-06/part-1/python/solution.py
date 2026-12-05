# 2023 Day 6 Part 1: Wait For It
# Original story: https://adventofcode.com/2023/day/6
# Problem: Multiply number of winning charge times per race.
# Approach: Solve integer inequality h*(T-h)>D with binary search boundaries.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART=1
text=Path("input.txt").read_text()
from math import prod
rows=[line.split(':',1)[1].split() for line in text.splitlines() if line.strip()]
def wins(t,d):
 lo,hi=0,t//2
 if hi*(t-hi)<=d:return 0
 while lo<hi:
  m=(lo+hi)//2
  if m*(t-m)>d:hi=m
  else:lo=m+1
 return t-2*lo+1
if PART==2:rows=[[''.join(r)] for r in rows]
print(prod(wins(t,d) for t,d in zip(*[list(map(int,r)) for r in rows])))
