# 2018 Day 13 Part 1: Mine Cart Madness
# Original story: https://adventofcode.com/2018/day/13
# Problem: Find first cart collision.
# Approach: Simulate reading-order turns, track occupied positions and curve/intersection direction.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path

PART=1
track=[list(row) for row in Path("input.txt").read_text().splitlines()]
vectors=[(0,-1),(1,0),(0,1),(-1,0)]
carts=[]
for y,row in enumerate(track):
    for x,c in enumerate(row):
        if c in "^>v<":
            d="^>v<".index(c)
            carts.append([x,y,d,0,True])
            row[x]="|" if d%2==0 else "-"
seen=set()
while True:
    active=sorted((i for i,p in enumerate(carts) if p[4]),key=lambda i:(carts[i][1],carts[i][0]))
    if not active or (PART==2 and len(active)==1):
        print(",".join(map(str,carts[active[0]][:2])) if active else "none")
        break
    signature=tuple(tuple(carts[i][:4]) for i in active)
    if signature in seen:
        print("none")
        break
    seen.add(signature)
    at={tuple(carts[i][:2]):i for i in active}
    for i in active:
        x,y,d,turn,alive=carts[i]
        if not alive: continue
        del at[x,y]
        dx,dy=vectors[d]
        x+=dx; y+=dy
        if (x,y) in at:
            if PART==1:
                print(f"{x},{y}")
                raise SystemExit
            j=at.pop((x,y)); carts[j][4]=False; carts[i][4]=False
            continue
        if y<0 or y>=len(track) or x<0 or x>=len(track[y]) or track[y][x] not in "-|/\\+":
            raise ValueError("cart left track")
        tile=track[y][x]
        if tile=="/": d^=1
        elif tile=="\\": d^=3
        elif tile=="+": d=(d+turn-1)%4; turn=(turn+1)%3
        carts[i]=[x,y,d,turn,True]; at[x,y]=i
