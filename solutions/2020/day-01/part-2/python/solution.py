# 2020 Day 1 Part 2: Report Repair
# Original story: https://adventofcode.com/2020/day/1
# Problem: Find three entries totaling 2020.
# Approach: Fix one value and run two-sum on remaining values.
# Provenance: Corrected implementation; original retained in source-original
# Version: 26.5.1

from pathlib import Path
nums=list(map(int,Path('input.txt').read_text().split()))
for i,a in enumerate(nums):
    seen=set()
    for b in nums[i+1:]:
        c=2020-a-b
        if c in seen:
            print(a*b*c);raise SystemExit
        seen.add(b)
