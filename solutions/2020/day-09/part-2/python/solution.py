# 2020 Day 9 Part 2: Encoding Error
# Original story: https://adventofcode.com/2020/day/9
# Problem: Find contiguous range totaling invalid value.
# Approach: Use sliding window for positive values and return min+max of range.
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
target=invalid(); prefix=0; seen={0:0}
for i,n in enumerate(nums,1):
    prefix+=n; start=seen.get(prefix-target)
    if start is not None and i-start>=2:
        seq=nums[start:i];print(min(seq)+max(seq));break
    seen.setdefault(prefix,i)
