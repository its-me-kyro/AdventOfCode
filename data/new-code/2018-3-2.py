from pathlib import Path
PART = 2
text = Path("input.txt").read_text().strip()
import re
from collections import Counter
claims=[list(map(int,re.findall(r'\d+',l))) for l in text.splitlines()]
counts=Counter((i,j) for _,x,y,w,h in claims for i in range(x,x+w) for j in range(y,y+h))
if PART==1:print(sum(v>1 for v in counts.values()))
else:print(next(k for k,x,y,w,h in claims if all(counts[i,j]==1 for i in range(x,x+w) for j in range(y,y+h))))
