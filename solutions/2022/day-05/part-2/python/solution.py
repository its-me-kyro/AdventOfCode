# 2022 Day 5 Part 2: Supply Stacks
# Original story: https://adventofcode.com/2022/day/5
# Problem: Move groups without reversing order.
# Approach: Slice top block and extend destination with original order.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
import re
from pathlib import Path
lines=Path('input.txt').read_text().splitlines()
sep=next(i for i,line in enumerate(lines) if not line.strip())
if sep==0: raise ValueError('Missing stack labels')
labels=list(re.finditer(r'\d+',lines[sep-1]))
ids=[int(m.group()) for m in labels]
if not ids or len(set(ids))!=len(ids) or min(ids)<1: raise ValueError('Invalid stack labels')
stacks={i:[] for i in ids}
for row in reversed(lines[:sep-1]):
    used=set()
    for m in re.finditer(r'\[([A-Z])\]',row):
        center=2*(m.start()+1)
        offsets=[abs(center-(label.start()+label.end()-1)) for label in labels]
        dist=min(offsets)
        if dist>2 or offsets.count(dist)!=1: raise ValueError('Unaligned crate')
        idx=ids[offsets.index(dist)]
        if idx in used: raise ValueError('Duplicate crate at position')
        used.add(idx);stacks[idx].append(m.group(1))
for line in lines[sep+1:]:
    if not line.strip(): continue
    m=re.fullmatch(r'\s*move (\d+) from (\d+) to (\d+)\s*',line)
    if not m: raise ValueError('Invalid move')
    n,src,dst=map(int,m.groups())
    if src not in stacks or dst not in stacks or n>len(stacks[src]): raise ValueError('Invalid move')
    if not n or src==dst: continue
    batch=stacks[src][-n:];del stacks[src][-n:]
    stacks[dst].extend(reversed(batch) if PART==1 else batch)
print(''.join(stacks[i][-1] for i in ids if stacks[i]))
