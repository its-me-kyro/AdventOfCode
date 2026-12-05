from pathlib import Path
PART=1
text=Path("input.txt").read_text()
from math import prod
rows=[line.split(':',1)[1].split() for line in text.splitlines() if line.strip()]
def wins(t,d):
 lo,hi=0,t//2
 if hi*(t-hi)<=d:return 0
 while lo<hi:
  m=(lo+hi)//2
  if m*(t-m)>d:hi=m
  else:lo=m+1
 return t-2*lo+1
if PART==2:rows=[[''.join(r)] for r in rows]
print(prod(wins(t,d) for t,d in zip(*[list(map(int,r)) for r in rows])))
