from pathlib import Path
PART = 1
text = Path("input.txt").read_text().strip()
from collections import Counter
from math import prod
c=Counter(map(int,text.split()));print(prod(sorted(c,key=c.get,reverse=PART==1)[:3]))
