# 2024 Day 7 Part 1: Bridge Repair
# Original story: https://adventofcode.com/2024/day/7
# Problem: Sum targets reachable with left-to-right addition/multiplication.
# Approach: DFS or DP over index and accumulator, respecting order.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
from pathlib import Path
from functools import lru_cache
total=0
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():continue
    key,data=line.split(':'); goal=int(key); nums=list(map(int,data.split()))
    if min([goal,*nums])<0:raise ValueError("expected nonnegative puzzle integers")
    scales=[10**len(str(n)) for n in nums]
    @lru_cache(None)
    def fits(i,t):
        n=nums[i]
        if i==0:return t==n
        if n==0 and t==0:return True # every prefix has at least one evaluation
        return (t>=n and fits(i-1,t-n) or n!=0 and t%n==0 and fits(i-1,t//n)
            or PART==2 and t%scales[i]==n and fits(i-1,t//scales[i]))
    if fits(len(nums)-1,goal):total+=goal
print(total)
