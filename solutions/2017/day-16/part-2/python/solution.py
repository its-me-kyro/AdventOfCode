# 2017 Day 16 Part 2: Permutation Promenade
# Original story: https://adventofcode.com/2017/day/16
# Problem: Dance one billion times.
# Approach: Detect arrangement cycle or exponentiate commuting position and label permutations.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
import sys
from string import ascii_lowercase
def opt(name,default):
    return int(sys.argv[sys.argv.index(name)+1]) if name in sys.argv else default
n=opt('--size',16); repetitions=opt('--rounds',1 if PART==1 else 1000000000)
positions=list(range(n)); labels=list(range(n))
for move in Path('input.txt').read_text().strip().split(','):
    if not move:continue
    t,x=move[0],move[1:]
    if t=='s':
        k=int(x)%n
        positions=positions[-k:]+positions[:-k] if k else positions
    elif t=='x':
        a,b=map(int,x.split('/'));positions[a],positions[b]=positions[b],positions[a]
    else:
        a,b=(ord(c)-97 for c in x.split('/'));labels=[b if i==a else a if i==b else i for i in labels]
def power(p,k):
    out=list(range(len(p)))
    while k:
        if k&1:out=[out[i] for i in p]
        p=[p[i] for i in p];k//=2
    return out
p,l=power(positions,repetitions),power(labels,repetitions)
print(''.join(ascii_lowercase[l[i]] for i in p))
