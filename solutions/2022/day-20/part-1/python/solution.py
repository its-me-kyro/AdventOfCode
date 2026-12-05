# 2022 Day 20 Part 1: Grove Positioning System
# Original story: https://adventofcode.com/2022/day/20
# Problem: Mix list then sum coordinates after zero.
# Approach: Track original item identities and move each by value modulo n-1.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART=1
from pathlib import Path
nums=list(map(int,Path("input.txt").read_text().split()))
key=1 if PART==1 else 811589153
nums=[x*key for x in nums]
if nums.count(0)!=1 or len(nums)<2: raise ValueError("need at least two values and one zero")
order=list(range(len(nums)))
for _ in range(1 if PART==1 else 10):
    for i,v in enumerate(nums):
        j=order.index(i); order.pop(j); order.insert((j+v)%len(order),i)
z=order.index(nums.index(0))
print(sum(nums[order[(z+d)%len(order)]] for d in (1000,2000,3000)))
