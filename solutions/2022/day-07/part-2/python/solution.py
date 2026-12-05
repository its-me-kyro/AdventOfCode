# 2022 Day 7 Part 2: No Space Left On Device
# Original story: https://adventofcode.com/2022/day/7
# Problem: Find smallest directory freeing enough space.
# Approach: Compute required deletion from capacity and current usage, minimize qualifying size.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
dirs={()};files={};here=()
def child(name):
    if not name or name in ('.','..') or '/' in name: raise ValueError('Invalid path name')
    return here+(name,)
for raw in Path('input.txt').read_text().splitlines():
    line=raw.strip()
    if not line or line=='$ ls': continue
    if line.startswith('$ cd '):
        name=line[5:]
        here=() if name=='/' else here[:-1] if name=='..' else child(name)
        if here in files: raise ValueError('File used as directory')
        dirs.add(here)
    elif line.startswith('dir '):
        path=child(line[4:])
        if path in files: raise ValueError('Duplicate entry has conflicting type')
        dirs.add(path)
    else:
        size,name=line.split(' ',1)
        if not size.isascii() or not size.isdigit(): raise ValueError('Invalid directory listing')
        path=child(name)
        if path in dirs or files.setdefault(path,int(size))!=int(size): raise ValueError('Conflicting listing')
totals=dict.fromkeys(dirs,0)
for path,value in files.items():
    for n in range(len(path)): totals[path[:n]]+=value
need=totals[()]-40_000_000
print(sum(n for n in totals.values() if n<=100_000) if PART==1 else 0 if need<=0 else min(n for n in totals.values() if n>=need))
