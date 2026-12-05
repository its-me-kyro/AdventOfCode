# 2020 Day 20 Part 1: Jurassic Jigsaw
# Original story: https://adventofcode.com/2020/day/20
# Problem: Multiply corner tile IDs.
# Approach: Canonicalize borders under reversal; corners have two unmatched sides.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
import re
from collections import Counter,defaultdict
from math import isqrt,prod

def rotate(g):return tuple(''.join(row) for row in zip(*g[::-1]))
def orientations(g):
    out=[]
    for base in (g,tuple(row[::-1] for row in g)):
        for _ in range(4):
            if base not in out:out.append(base)
            base=rotate(base)
    return out

def edges(g):return g[0], ''.join(r[-1] for r in g),g[-1],''.join(r[0] for r in g)
def canonical(e):return min(e,e[::-1])
tiles={}
for block in re.split(r'\n\s*\n',text):
    header,*g=block.splitlines();tiles[int(re.search(r'\d+',header)[0])]=tuple(g)
edge_ids=defaultdict(set)
for ident,g in tiles.items():
    for e in edges(g):edge_ids[canonical(e)].add(ident)
def outer(e):return len(edge_ids[canonical(e)])==1
print(prod(i for i,g in tiles.items() if sum(map(outer,edges(g)))==2))
