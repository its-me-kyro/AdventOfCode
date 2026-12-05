from pathlib import Path
text = Path("input.txt").read_text().strip()
from math import gcd
a,b=text.splitlines(); t=int(a); buses=[(i,int(x)) for i,x in enumerate(b.split(',')) if x!='x']
t=0; step=1
for i,b in buses:
    g=gcd(step,b)
    if (t+i)%g: raise ValueError('Inconsistent bus constraints')
    while (t+i)%b:t+=step
    step=step//g*b
print(t)
