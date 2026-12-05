# 2023 Day 11 Part 1: Cosmic Expansion
# Original story: https://adventofcode.com/2023/day/11
# Problem: Sum pairwise distances after empty rows/cols expand.
# Approach: Transform coordinates by prefix count of empty rows/columns, sum Manhattan distances.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import argparse

PART = 1
parser=argparse.ArgumentParser()
parser.add_argument("--factor",type=int,default=2 if PART==1 else 1_000_000)
factor=parser.parse_args().factor
if factor<1:
    raise ValueError("positive expansion factor required")
g=Path("input.txt").read_text().splitlines()
points=[(y,x) for y,row in enumerate(g) for x,c in enumerate(row) if c=='#']
def distance(coords):
    rank={value:i for i,value in enumerate(sorted(set(coords)))}
    expanded=sorted(value+(factor-1)*(value-rank[value]) for value in coords)
    total=prefix=0
    for i,n in enumerate(expanded):
        total += i*n-prefix
        prefix += n
    return total
print(distance([y for y,x in points])+distance([x for y,x in points]))
