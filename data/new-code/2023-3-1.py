from pathlib import Path
PART = 1
text = Path("input.txt").read_text().strip()
import re
from collections import defaultdict
a=text.splitlines();gears=defaultdict(list);ans=0
for y,row in enumerate(a):
    for m in re.finditer(r'\d+',row):
        n=int(m.group());symbol=False
        for j in range(max(0,y-1),min(len(a),y+2)):
            for i in range(max(0,m.start()-1),min(len(a[j]),m.end()+1)):
                c=a[j][i];symbol|=not c.isdigit() and c!='.'
                if c=='*':gears[i,j].append(n)
        if symbol:ans+=n
print(ans if PART==1 else sum(v[0]*v[1] for v in gears.values() if len(v)==2))
