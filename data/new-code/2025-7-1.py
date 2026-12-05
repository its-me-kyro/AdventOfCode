from pathlib import Path
PART = 1
text = Path("input.txt").read_text()
from collections import defaultdict
rows=text.splitlines(); start=rows[0].index('S'); beam={start:1}; splits=0;finished=0
for row in rows[1:]:
    nxt=defaultdict(int)
    for c,n in beam.items():
        if not 0<=c<len(row):finished+=n;continue
        if row[c]=='^':
            splits+=1
            for k in (c-1,c+1):
                if 0<=k<len(row):nxt[k]+=n
                else:finished+=n
        else:nxt[c]+=n
    beam=nxt
print(splits if PART==1 else sum(beam.values())+finished)
