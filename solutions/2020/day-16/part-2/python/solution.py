# 2020 Day 16 Part 2: Ticket Translation
# Original story: https://adventofcode.com/2020/day/16
# Problem: Find product of departure fields on own ticket.
# Approach: Filter valid tickets; intersect column candidates and solve bipartite assignment.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
import re
from math import prod
rules_s,own_s,near_s=re.split(r'\n\s*\n',text)
rules={}
for line in rules_s.splitlines():
    name,s=line.split(': '); vals=list(map(int,re.findall(r'\d+',s))); rules[name]=list(zip(vals[::2],vals[1::2]))
own=list(map(int,own_s.splitlines()[1].split(',')))
near=[list(map(int,s.split(','))) for s in near_s.splitlines()[1:]]
def fits(v,r):return any(a<=v<=b for a,b in r)
def valid(v):return any(fits(v,r) for r in rules.values())
rows=[own]+[row for row in near if all(map(valid,row))]
opts={i:{name for name,r in rules.items() if all(fits(row[i],r) for row in rows)} for i in range(len(own))}
def assign(remaining,used):
    if not remaining:return {}
    i=min(remaining,key=lambda i:len(opts[i]-used))
    for name in sorted(opts[i]-used):
        rest=assign(remaining-{i},used|{name})
        if rest is not None:return {i:name,**rest}
    return None
mapping=assign(set(opts),set())
if mapping is None:raise ValueError('No field assignment')
print(prod(own[i] for i,name in mapping.items() if name.startswith('departure')))
