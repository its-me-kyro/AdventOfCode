# 2020 Day 10 Part 1: Adapter Array
# Original story: https://adventofcode.com/2020/day/10
# Problem: Multiply counts of 1- and 3-jolt differences.
# Approach: Sort with outlet zero and device max+3.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
from collections import Counter
nums=sorted(map(int,text.split())); nums=[0]+nums+[nums[-1]+3]
c=Counter(b-a for a,b in zip(nums,nums[1:]));print(c[1]*c[3])
