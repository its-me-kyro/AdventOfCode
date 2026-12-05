EXACT=False

from itertools import groupby
from pathlib import Path
import re

text=Path("input.txt").read_text().strip()
m=re.fullmatch(r"(\d+)-(\d+)",text)
if not m: raise ValueError("expected a low-high range")
lo,hi=map(int,m.groups())
if lo>hi: raise ValueError("range must be ascending")
count=0
for n in range(max(100000,lo),min(999999,hi)+1):
    s=str(n)
    if any(a>b for a,b in zip(s,s[1:])):
        continue
    runs=[sum(1 for _ in g) for _,g in groupby(s)]
    count+=any(x==2 if EXACT else x>=2 for x in runs)
print(count)
