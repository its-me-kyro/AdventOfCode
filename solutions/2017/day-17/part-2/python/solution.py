# 2017 Day 17 Part 2: Spinlock
# Original story: https://adventofcode.com/2017/day/17
# Problem: Find value after zero after 50 million insertions.
# Approach: Track insertion position and only update result when position is one.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
import sys
s=int(Path('input.txt').read_text())
n=int(sys.argv[sys.argv.index('--insertions')+1]) if '--insertions' in sys.argv else (2017 if PART==1 else 50000000)
pos=0
if PART==1:
    ring=[0]
    for i in range(1,n+1):
        pos=(pos+s)%i+1
        ring.insert(pos,i)
    print(ring[(pos+1)%len(ring)])
else:
    after_zero=0
    for i in range(1,n+1):
        pos=(pos+s)%i+1
        if pos==1:after_zero=i
    print(after_zero)
