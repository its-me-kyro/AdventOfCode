# 2024 Day 12 Part 2: Garden Groups
# Original story: https://adventofcode.com/2024/day/12
# Problem: Sum area times number of straight sides.
# Approach: Count convex and concave corners per region cell; total corners equals sides.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path

PART = 2
g = Path('input.txt').read_text().splitlines()
h,w=len(g),len(g[0])
assert w and all(len(row)==w for row in g)
dirs=((1,0),(0,1),(-1,0),(0,-1))
seen=set()
total=0
for y in range(h):
    for x in range(w):
        if (x,y) in seen:continue
        kind=g[y][x]
        def same(a,b):
            return 0<=a<w and 0<=b<h and g[b][a]==kind
        seen.add((x,y))
        queue=[(x,y)]
        perimeter=corners=0
        for i,j in queue:
            for k,(dx,dy) in enumerate(dirs):
                a,b=i+dx,j+dy
                u,v=dirs[(k+1)%4]
                first=same(a,b)
                second=same(i+u,j+v)
                if not first:
                    perimeter+=1
                elif (a,b) not in seen:
                    seen.add((a,b))
                    queue.append((a,b))
                corners+=not first and not second or first and second and not same(a+u,b+v)
        total+=len(queue)*(perimeter if PART==1 else corners)
print(total)
