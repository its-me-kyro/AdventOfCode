# 2017 Day 21 Part 1: Fractal Art
# Original story: https://adventofcode.com/2017/day/21
# Problem: Count lit pixels after five enhancement rounds.
# Approach: Index rules by rotations/reflections, split grid into 2 or 3 blocks and stitch outputs.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

import argparse
from pathlib import Path

PART = 1
cli=argparse.ArgumentParser()
cli.add_argument('--steps',type=int,default=5 if PART==1 else 18)
steps=cli.parse_args().steps
if steps<0: raise ValueError('negative steps')
rules={}
def rotate(g):
    return tuple(''.join(row) for row in zip(*g[::-1]))
for line in Path('input.txt').read_text().splitlines():
    if not line.strip():continue
    a,b=map(str.strip,line.split('=>'));g=tuple(a.split('/'))
    for _ in range(4):
        for key in (g,tuple(row[::-1] for row in g)):
            if key in rules and rules[key]!=b.split('/'):raise ValueError('inconsistent rules')
            rules[key]=b.split('/')
        g=rotate(g)
g=['.#.','..#','###']
for _ in range(steps):
    d=2 if len(g)%2==0 else 3
    nxt=[]
    for y in range(0,len(g),d):
        tiles=[rules[tuple(row[x:x+d] for row in g[y:y+d])] for x in range(0,len(g),d)]
        nxt.extend(''.join(rows) for rows in zip(*tiles))
    g=nxt
print(sum(row.count('#') for row in g))
