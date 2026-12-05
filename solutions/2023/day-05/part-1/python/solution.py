# 2023 Day 5 Part 1: If You Give A Seed A Fertilizer
# Original story: https://adventofcode.com/2023/day/5
# Problem: Find minimum location from individual seeds.
# Approach: Apply first matching range translation per map stage, identity otherwise.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART=1
text=Path("input.txt").read_text()
sections=text.strip().split('\n\n')
seeds=list(map(int,sections[0].split(':')[1].split()))
stages=[[tuple(map(int,line.split())) for line in s.splitlines()[1:] if line.strip()] for s in sections[1:]]
if PART==1:
 for stage in stages:
  seeds=[next((d+x-a for d,a,n in stage if a<=x<a+n),x) for x in seeds]
 print(min(seeds))
else:
 if len(seeds)%2: raise ValueError("incomplete seed range")
 intervals=[(a,a+n) for a,n in zip(seeds[::2],seeds[1::2]) if n]
 for stage in stages:
  pending=intervals
  out=[]
  for d,s,n in stage:
   rest=[]
   for lo,hi in pending:
    l,r=max(lo,s),min(hi,s+n)
    if l>=r: rest.append((lo,hi)); continue
    out.append((d+l-s,d+r-s))
    if lo<l:rest.append((lo,l))
    if r<hi:rest.append((r,hi))
   pending=rest
  intervals=[]
  for lo,hi in sorted(out+pending):
   if intervals and lo<=intervals[-1][1]:
    a,b=intervals.pop();intervals.append((a,max(b,hi)))
   else:intervals.append((lo,hi))
 print(min(a for a,b in intervals))
