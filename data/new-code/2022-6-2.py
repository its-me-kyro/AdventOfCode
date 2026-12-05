PART = 2
from pathlib import Path
s=Path('input.txt').read_text().strip()
n=4 if PART==1 else 14
last={}; begin=0
for i,c in enumerate(s):
    begin=max(begin,last.get(c,-1)+1);last[c]=i
    if i-begin+1>=n:
        print(i+1);break
else: print(-1)
