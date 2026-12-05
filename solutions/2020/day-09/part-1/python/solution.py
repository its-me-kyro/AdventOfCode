# 2020 Day 9 Part 1: Encoding Error
# Original story: https://adventofcode.com/2020/day/9
# Problem: Find first value not sum of two distinct previous 25 entries.
# Approach: Maintain window and test two-sum with multiplicities.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
import argparse
parser=argparse.ArgumentParser();parser.add_argument('--preamble',type=int,default=25);k=parser.parse_args().preamble
nums=list(map(int,text.split()))
def invalid():
    for i in range(k,len(nums)):
        seen=set(); n=nums[i]
        for a in nums[i-k:i]:
            if n-a in seen: break
            seen.add(a)
        else: return n
    raise ValueError('No invalid number')
print(invalid())
