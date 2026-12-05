# 2017 Day 17 Part 1: Spinlock
# Original story: https://adventofcode.com/2017/day/17
# Problem: Find value after 2017 in circular buffer.
# Approach: Insert each new value at (pos+step)%length+1.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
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
