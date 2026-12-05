# 2020 Day 15 Part 2: Rambunctious Recitation
# Original story: https://adventofcode.com/2020/day/15
# Problem: Find 30 millionth number.
# Approach: Use dense integer array of last turns for speed, updating in O(n).
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
from array import array

def spoken_at(start, target):
    """Store the most recent turn BEFORE the current spoken number."""
    if not start or target < 1 or min(start)<0: raise ValueError('Expected nonnegative starting numbers and a positive turn')
    if target<=len(start): return start[target-1]
    last=array('I',[0])*target  # 0 means never seen; turns are one-based
    outside={}
    for turn,n in enumerate(start[:-1],1):
        if n<target:last[n]=turn
        else:outside[n]=turn
    current=start[-1]
    for turn in range(len(start),target):
        if current<target:
            previous=last[current];last[current]=turn
        else:
            previous=outside.get(current,0);outside[current]=turn
        current=turn-previous if previous else 0
    return current

start=list(map(int,text.split(',')))
print(spoken_at(start,30_000_000))
