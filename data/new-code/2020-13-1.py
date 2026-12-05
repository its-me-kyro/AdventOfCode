from pathlib import Path
text = Path("input.txt").read_text().strip()
from math import gcd
a,b=text.splitlines(); t=int(a); buses=[(i,int(x)) for i,x in enumerate(b.split(',')) if x!='x']
wait,bus=min(((-t)%b,b) for _,b in buses);print(wait*bus)
