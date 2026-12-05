# 2019 Day 14 Part 1: Space Stoichiometry
# Original story: https://adventofcode.com/2019/day/14
# Problem: Find ORE for one FUEL.
# Approach: Expand chemical demand using ceil batches and surplus inventory until only ORE remains.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
from collections import defaultdict
import sys
part=1
def pair(t):
    n,k=t.split();return int(n),k
rules={}
for line in Path('input.txt').read_text().splitlines():
    if not line.strip():continue
    ingredients,out=line.split('=>');count,name=pair(out)
    rules[name]=count,[pair(x) for x in ingredients.split(',')]
def ore(fuel):
    need=[(fuel,'FUEL')];stock=defaultdict(int);total=0
    while need:
        n,k=need.pop()
        if k=='ORE':total+=n;continue
        use=min(n,stock[k]);stock[k]-=use;n-=use
        if not n:continue
        size,req=rules[k];times=(n+size-1)//size
        stock[k]+=times*size-n
        need.extend((m*times,j) for m,j in req)
    return total
if part==1:print(ore(1))
else:
    budget=int(sys.argv[2]) if len(sys.argv)>1 else 10**12
    lo,hi=0,1
    while ore(hi)<=budget:lo,hi=hi,2*hi
    while hi-lo>1:
        mid=(hi+lo)//2
        if ore(mid)<=budget:lo=mid
        else:hi=mid
    print(lo)
