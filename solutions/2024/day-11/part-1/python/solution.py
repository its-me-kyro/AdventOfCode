# 2024 Day 11 Part 1: Plutonian Pebbles
# Original story: https://adventofcode.com/2024/day/11
# Problem: Count stones after 25 blinks.
# Approach: Apply 0→1, split even digit lengths, otherwise multiply by 2024 using frequency map.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from functools import cache
from pathlib import Path
import argparse

ap=argparse.ArgumentParser()
ap.add_argument('--blinks',type=int,default=25 if 1 == 1 else 75)
n=ap.parse_args().blinks
if not 0 <= n <= 200:
    ap.error('blink count must be 0..200')

@cache
def count(stone, t):
    if t == 0:
        return 1
    if stone == 0:
        return count(1,t-1)
    s = str(stone)
    if len(s)%2 == 0:
        k = len(s)//2
        return count(int(s[:k]),t-1)+count(int(s[k:]),t-1)
    return count(stone*2024,t-1)

stones=list(map(int,Path('input.txt').read_text().split()))
if any(s<0 for s in stones):
    raise ValueError('negative engraving')
print(sum(count(s,n) for s in stones))
