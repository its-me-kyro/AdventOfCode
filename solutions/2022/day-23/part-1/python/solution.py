# 2022 Day 23 Part 1: Unstable Diffusion
# Original story: https://adventofcode.com/2022/day/23
# Problem: Count empty ground after ten rounds of elf moves.
# Approach: Propose moves by rotating direction priorities, cancel contested targets, update simultaneously.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART=1
from pathlib import Path
from collections import Counter
elves={(r,c) for r,row in enumerate(Path("input.txt").read_text().splitlines()) for c,ch in enumerate(row) if ch=="#"}
if not elves: raise ValueError("no elves")
groups=(((-1,0),(-1,-1),(-1,1)),((1,0),(1,-1),(1,1)),((0,-1),(-1,-1),(1,-1)),((0,1),(-1,1),(1,1)))
neighbors=[(r,c) for r in (-1,0,1) for c in (-1,0,1) if r or c]
rounds=0
while PART==2 or rounds<10:
    proposed={}
    for r,c in elves:
        if not any((r+a,c+b) in elves for a,b in neighbors): continue
        for k in range(4):
            g=groups[(rounds+k)%4]
            if all((r+a,c+b) not in elves for a,b in g):
                a,b=g[0];proposed[(r,c)]=(r+a,c+b);break
    count=Counter(proposed.values())
    moves={p:q for p,q in proposed.items() if count[q]==1}
    elves=(elves-moves.keys())|set(moves.values())
    rounds+=1
    if PART==2 and not moves:break
if PART==2: print(rounds)
else:
    r,c=zip(*elves);print((max(r)-min(r)+1)*(max(c)-min(c)+1)-len(elves))
