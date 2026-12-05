# 2017 Day 19 Part 1: A Series of Tubes
# Original story: https://adventofcode.com/2017/day/19
# Problem: Collect letters along diagram path.
# Approach: Follow straight until plus junction, then choose valid perpendicular path.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
from pathlib import Path
grid=Path('input.txt').read_text().splitlines()
x,y=grid[0].index('|'),0
dx,dy=0,1
def get(x,y):
    return grid[y][x] if 0<=y<len(grid) and 0<=x<len(grid[y]) else ' '
letters=[];steps=0
while (tile:=get(x,y))!=' ':
    steps+=1
    if tile.isalpha():letters.append(tile)
    if tile=='+':
        options=[(a,b) for a,b in ((-dy,dx),(dy,-dx)) if get(x+a,y+b)!=' ']
        if not options:break
        if len(options)!=1:raise ValueError('Ambiguous turn')
        dx,dy=options[0]
    x+=dx;y+=dy
print(''.join(letters) if PART==1 else steps)
