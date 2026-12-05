# 2024 Day 16 Part 1: Reindeer Maze
# Original story: https://adventofcode.com/2024/day/16
# Problem: Find minimum score with turn cost 1000 and move cost one.
# Approach: Dijkstra over position and heading starting east, separate rotation and forward edges.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
from pathlib import Path
import heapq

grid = Path("input.txt").read_text().strip().splitlines()
cells = {(x,y) for y,row in enumerate(grid) for x,c in enumerate(row) if c!="#"}
start = next((x,y) for x,y in cells if grid[y][x]=="S")
end = next((x,y) for x,y in cells if grid[y][x]=="E")
directions = [(1,0),(0,1),(-1,0),(0,-1)]
targets = [(end[0], end[1], d) for d in range(4)]

def distances(sources, reverse=False):
    dist = {s:0 for s in sources}
    queue = [(0,s) for s in sources]
    heapq.heapify(queue)
    while queue:
        cost, state = heapq.heappop(queue)
        if cost!=dist[state]: continue
        x,y,d = state
        dx,dy = directions[d]
        if reverse: dx,dy=-dx,-dy
        edges=[((x,y,(d+1)%4),1000),((x,y,(d-1)%4),1000)]
        if (x+dx,y+dy) in cells: edges.append(((x+dx,y+dy,d),1))
        for v,w in edges:
            if cost+w<dist.get(v,float("inf")):
                dist[v]=cost+w
                heapq.heappush(queue,(cost+w,v))
    return dist
ahead = distances([(start[0],start[1],0)])
best = min(ahead.get(t,float("inf")) for t in targets)
if best==float("inf"):
    print(-1 if PART==1 else 0)
elif PART==1:
    print(best)
else:
    back = distances(targets, True)
    print(len({(x,y) for (x,y,d),c in ahead.items() if c+back.get((x,y,d),float("inf"))==best}))
