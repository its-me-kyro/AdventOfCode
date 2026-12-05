from pathlib import Path
text = Path("input.txt").read_text().strip()
from collections import Counter
import re
moves={'e':(1,0),'w':(-1,0),'ne':(1,-1),'nw':(0,-1),'se':(0,1),'sw':(-1,1)}
black=set()
for line in text.splitlines():
    x=y=0
    for d in re.findall(r'[ns]?[ew]',line):a,b=moves[d];x+=a;y+=b
    black.symmetric_difference_update({(x,y)})
for _ in range(100):
    counts=Counter((x+dx,y+dy) for x,y in black for dx,dy in moves.values())
    black={p for p,n in counts.items() if n==2 or n==1 and p in black}
print(len(black))
