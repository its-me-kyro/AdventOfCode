# 2018 Day 22 Part 2: Mode Maze
# Original story: https://adventofcode.com/2018/day/22
# Problem: Find shortest rescue time using equipment restrictions.
# Approach: Dijkstra/A* on coordinate and tool, switch cost seven and movement cost one.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 2
text=Path("input.txt").read_text()
import re,heapq
depth,tx,ty=map(int,re.findall(r'\d+',text))
grid=[]
def region(x,y):
    h=len(grid);w=len(grid[0]) if h else 0
    if y>=h or x>=w:
        nw=max(1,w*2,x+1);nh=max(1,h*2,y+1)
        # Grow only the dimensions which need new cells.
        if x<w:nw=w
        if y<h:nh=h
        for row in grid:row.extend([0]*(nw-w))
        grid.extend([[0]*nw for _ in range(nh-h)])
        for yy in range(nh):
            for xx in range(w if yy<h else 0,nw):
                if (xx,yy) in ((0,0),(tx,ty)):v=0
                elif yy==0:v=xx*16807
                elif xx==0:v=yy*48271
                else:v=grid[yy][xx-1]*grid[yy-1][xx]
                grid[yy][xx]=(v+depth)%20183
    return grid[y][x]%3
if PART==1:
    region(tx,ty)
    print(sum(grid[y][x]%3 for y in range(ty+1) for x in range(tx+1)))
else:
    # Tool index is the region type where it is forbidden; torch is 1.
    TORCH=1
    start=(0,0,TORCH); end=(tx,ty,TORCH)
    if region(0,0)==TORCH or region(tx,ty)==TORCH:raise ValueError('torch forbidden at start or goal')
    dist={start:0};heap=[(tx+ty,0,start)]
    def relax(s,c):
        if c<dist.get(s,float('inf')):
            dist[s]=c
            heapq.heappush(heap,(c+abs(tx-s[0])+abs(ty-s[1])+7*(s[2]!=TORCH),c,s))
    while heap:
        _,cost,s=heapq.heappop(heap)
        if cost!=dist[s]:continue
        if s==end:print(cost);break
        x,y,t=s;r=region(x,y)
        relax((x,y,3-r-t),cost+7)
        for xx,yy in ((x+1,y),(x-1,y),(x,y+1),(x,y-1)):
            if xx>=0 and yy>=0 and region(xx,yy)!=t:relax((xx,yy,t),cost+1)
