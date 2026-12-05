# 2023 Day 10 Part 1: Pipe Maze
# Original story: https://adventofcode.com/2023/day/10
# Problem: Find maximum distance on closed pipe loop.
# Approach: Determine start connections and trace loop; distance is half loop length.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path

PART = 1
rows = Path("input.txt").read_text().splitlines()
h, w = len(rows), len(rows[0])
dirs = [(-1,0),(0,1),(1,0),(0,-1)]
shape = {'|':(0,2),'-':(1,3),'L':(0,1),'J':(0,3),'7':(2,3),'F':(1,2)}
start, = [(y,x) for y,row in enumerate(rows) for x,c in enumerate(row) if c == 'S']
def step(pos,d):
    return (pos[0]+dirs[d][0],pos[1]+dirs[d][1])
def edges(pos):
    return shape.get(rows[pos[0]][pos[1]],()) if 0<=pos[0]<h and 0<=pos[1]<w else ()
initial = [d for d in range(4) if (d+2)%4 in edges(step(start,d))]
if len(initial)!=2:
    raise ValueError("start does not have two connections")
pos, direction = start, initial[0]
length = area = 0
visited = {start}
while True:
    nxt = step(pos,direction)
    area += pos[1]*nxt[0]-nxt[1]*pos[0]
    length += 1
    if nxt==start:
        if (direction+2)%4 != initial[1]:
            raise ValueError("bad return to start")
        break
    incoming=(direction+2)%4
    connections=edges(nxt)
    if nxt in visited or incoming not in connections:
        raise ValueError("broken loop")
    visited.add(nxt)
    direction = connections[1] if connections[0]==incoming else connections[0]
    pos = nxt
# The tile centers form a simple lattice polygon. All edges have unit length.
print(length//2 if PART==1 else (abs(area)-length+2)//2)
