# 2020 Day 20 Part 2: Jurassic Jigsaw
# Original story: https://adventofcode.com/2020/day/20
# Problem: Assemble image and count roughness after monsters.
# Approach: Backtrack tile orientations matching edges, strip borders, scan all image orientations for pattern and subtract covered pixels.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
import re
from collections import Counter,defaultdict
from math import isqrt,prod

def rotate(g):return tuple(''.join(row) for row in zip(*g[::-1]))
def orientations(g):
    out=[]
    for base in (g,tuple(row[::-1] for row in g)):
        for _ in range(4):
            if base not in out:out.append(base)
            base=rotate(base)
    return out

def edges(g):return g[0], ''.join(r[-1] for r in g),g[-1],''.join(r[0] for r in g)
def canonical(e):return min(e,e[::-1])
tiles={}
for block in re.split(r'\n\s*\n',text):
    header,*g=block.splitlines();tiles[int(re.search(r'\d+',header)[0])]=tuple(g)
edge_ids=defaultdict(set)
for ident,g in tiles.items():
    for e in edges(g):edge_ids[canonical(e)].add(ident)
def outer(e):return len(edge_ids[canonical(e)])==1
n=isqrt(len(tiles));assert n*n==len(tiles)
board=[];used=set();opts={i:orientations(g) for i,g in tiles.items()}
def place():
    if len(board)==n*n:return True
    y,x=divmod(len(board),n)
    top=edges(board[-n][1])[2] if y else None
    left=edges(board[-1][1])[1] if x else None
    candidates=set(tiles)-used
    if top is not None:candidates &= edge_ids[canonical(top)]
    if left is not None:candidates &= edge_ids[canonical(left)]
    for i in sorted(candidates):
        for g in opts[i]:
            a,b,c,d=edges(g)
            if (top is not None and a!=top) or (left is not None and d!=left):continue
            if (outer(a),outer(b),outer(c),outer(d))!=(y==0,x==n-1,y==n-1,x==0):continue
            board.append((i,g));used.add(i)
            if place():return True
            used.remove(i);board.pop()
    return False
if not place():raise ValueError('No tile assembly')
size=len(board[0][1]);img=tuple(''.join(board[y*n+x][1][r][1:-1] for x in range(n)) for y in range(n) for r in range(1,size-1))
monster=('                  # ','#    ##    ##    ###',' #  #  #  #  #  #   ')
points=[(x,y) for y,row in enumerate(monster) for x,c in enumerate(row) if c=='#']
best=0
for g in orientations(img):
    covered=set()
    for y in range(len(g)-2):
        for x in range(len(g[0])-19):
            cells={(x+dx,y+dy) for dx,dy in points}
            if all(g[b][a]=='#' for a,b in cells):covered.update(cells)
    best=max(best,len(covered))
print(sum(row.count('#') for row in img)-best)
