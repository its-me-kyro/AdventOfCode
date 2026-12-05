# 2025 Day 2 Part 2: Gift Shop
# Original story: https://adventofcode.com/2025/day/2
# Problem: Include any repeated shorter digit sequence at least twice.
# Approach: Generate repetitions of all feasible base lengths, exclude leading zero and deduplicate invalid IDs before summing.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 2
text = Path("input.txt").read_text().strip()
ranges=[tuple(map(int,s.split('-'))) for s in text.split(',')];ans=0
for lo,hi in ranges:
    invalid=set()
    for length in range(2,len(str(hi))+1):
        for k in range(1,length//2+1):
            if length%k or PART==1 and length!=2*k:continue
            factor=sum(10**(k*i) for i in range(length//k))
            a=max(10**(k-1),(lo+factor-1)//factor);b=min(10**k-1,hi//factor)
            invalid.update(i*factor for i in range(a,b+1))
    ans+=sum(invalid)
print(ans)
