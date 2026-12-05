# 2024 Day 22 Part 2: Monkey Market
# Original story: https://adventofcode.com/2024/day/22
# Problem: Find four-change sequence maximizing bananas.
# Approach: Track price differences, add each buyer's first occurrence sale price per four-tuple, maximize totals.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import argparse
from collections import defaultdict, deque

PART=2
cli=argparse.ArgumentParser()
cli.add_argument('--rounds',type=int,default=2000)
rounds=cli.parse_args().rounds
if rounds<0:raise ValueError('negative rounds')
mask=(1<<24)-1
def step(s):
    s=(s^(s<<6))&mask
    s=(s^(s>>5))&mask
    return (s^(s<<11))&mask
buyers=list(map(int,Path('input.txt').read_text().split()))
if any(x<0 for x in buyers):raise ValueError('seeds must be nonnegative')
total=0; sales=defaultdict(int)
for seed in buyers:
    s=seed&mask
    prev=seed%10
    changes=deque(maxlen=4); seen=set()
    for _ in range(rounds):
        s=step(s)
        if PART==2:
            price=s%10;changes.append(price-prev);prev=price
            if len(changes)==4:
                key=tuple(changes)
                if key not in seen:
                    seen.add(key);sales[key]+=price
    total+=s if rounds else seed
print(total if PART==1 else max(sales.values(),default=0))
