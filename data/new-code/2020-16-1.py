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
print(sum(v for row in near for v in row if not valid(v)))
