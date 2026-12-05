# 2020 Day 11 Part 2: Seating System
# Original story: https://adventofcode.com/2020/day/11
# Problem: Use first visible seat in each direction, threshold five.
# Approach: Precompute visible-neighbor lists and iterate until stable.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
grid=text.splitlines(); h=len(grid);w=len(grid[0]);seats={(x,y) for y,row in enumerate(grid) for x,c in enumerate(row) if c!='.'}
def solve(visible,limit):
    neighbors={}
    for x,y in seats:
        ns=[]
        for dx in (-1,0,1):
            for dy in (-1,0,1):
                if dx==dy==0: continue
                a,b=x+dx,y+dy
                while 0<=a<w and 0<=b<h:
                    if (a,b) in seats: ns.append((a,b));break
                    if not visible: break
                    a+=dx;b+=dy
        neighbors[x,y]=ns
    occ={(x,y) for x,y in seats if grid[y][x]=='#'}
    while True:
        nxt={p for p in seats if (sum(q in occ for q in neighbors[p])<limit if p in occ else not any(q in occ for q in neighbors[p]))}
        if nxt==occ:return len(occ)
        occ=nxt
print(solve(True,5))
