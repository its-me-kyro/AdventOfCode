# 2019 Day 3 Part 2: Crossed Wires
# Original story: https://adventofcode.com/2019/day/3
# Problem: Find intersection with smallest combined steps.
# Approach: Store first visit step for each wire and minimize summed steps.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 2
text = Path("input.txt").read_text().strip()
def trace(line):
    x=y=step=0;seen={}
    for move in line.split(','):
        dx,dy={'R':(1,0),'L':(-1,0),'U':(0,1),'D':(0,-1)}[move[0]]
        for _ in range(int(move[1:])):
            x+=dx;y+=dy;step+=1;seen.setdefault((x,y),step)
    return seen
a,b=map(trace,text.splitlines());points=(a.keys()&b.keys())-{(0,0)}
print(min(abs(x)+abs(y) if PART==1 else a[x,y]+b[x,y] for x,y in points))
