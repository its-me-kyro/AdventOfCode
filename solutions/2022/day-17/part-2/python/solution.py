# 2022 Day 17 Part 2: Pyroclastic Flow
# Original story: https://adventofcode.com/2022/day/17
# Problem: Find height after trillion rocks.
# Approach: Detect cycle of shape index, jet index and canonical reachable top contour; skip repeated periods.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import argparse
parser=argparse.ArgumentParser()
parser.add_argument('--rocks',type=int,default=2022 if 2==1 else 10**12)
target=parser.parse_args().rocks
jets=Path("input.txt").read_text().strip()
if not jets or any(v not in "<>" for v in jets): raise ValueError("invalid jet pattern")
shapes=[[(0,0),(1,0),(2,0),(3,0)],[(1,0),(0,1),(1,1),(2,1),(1,2)],
        [(0,0),(1,0),(2,0),(2,1),(2,2)],[(0,0),(0,1),(0,2),(0,3)],
        [(0,0),(1,0),(0,1),(1,1)]]
rows=[127]
top=jet=rock=added=0
window=48
seen={}
minima=[]
skipped=False
while rock<target:
    if not skipped and top>=window:
        # A repeated slice is a candidate, not a proof. Check every
        # collision query during the candidate period stayed in that slice.
        key=(rock%len(shapes),jet,bytes(rows[top-window+1:top+1]))
        if key in seen:
            before, height=seen[key]
            if min(minima[before:rock])>height-window:
                periods=(target-rock)//(rock-before)
                if periods:
                    added+=periods*(top-height)
                    rock+=periods*(rock-before)
                    skipped=True
                    if rock==target: break
            else:
                # A deeper dependency invalidates this slice size.
                window=max(2*window,height-min(minima[before:rock])+1)
                seen.clear()
        if not skipped:
            seen[key]=(rock,top)
    shape=shapes[rock%len(shapes)]
    x,y,low=2,top+4,top+4
    def legal(x,y):
        global low
        low=min(low,y)
        return all(0<=x+dx<7 and y+dy>0 and
                   (y+dy>=len(rows) or not rows[y+dy]>>(x+dx)&1) for dx,dy in shape)
    while True:
        dx=1 if jets[jet]=='>' else -1
        jet=(jet+1)%len(jets)
        if legal(x+dx,y): x+=dx
        if legal(x,y-1): y-=1
        else: break
    for dx,dy in shape:
        yy=y+dy
        while len(rows)<=yy: rows.append(0)
        rows[yy]|=1<<(x+dx)
        top=max(top,yy)
    minima.append(low)
    rock+=1
print(top+added)
