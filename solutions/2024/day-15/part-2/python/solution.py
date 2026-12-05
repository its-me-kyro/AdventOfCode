# 2024 Day 15 Part 2: Warehouse Woes
# Original story: https://adventofcode.com/2024/day/15
# Problem: Use two-cell-wide boxes.
# Approach: For each push discover all dependent boxes, reject wall collisions, move all simultaneously.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
from collections import deque

map_text, moves = Path("input.txt").read_text().strip().split("\n\n", 1)
rows = map_text.splitlines()
scale = PART
walls, boxes = set(), set()
for y, row in enumerate(rows):
    for x, c in enumerate(row):
        if c == "#":
            walls.update((scale*x+i,y) for i in range(scale))
        elif c == "O":
            boxes.add((scale*x,y))
        elif c == "@":
            robot = (scale*x,y)
directions = {"<":(-1,0),">":(1,0),"^":(0,-1),"v":(0,1)}

def owner(point):
    x,y = point
    for i in range(scale):
        if (x-i,y) in boxes:
            return (x-i,y)
    return None

for instruction in moves:
    if instruction.isspace(): continue
    dx,dy = directions[instruction]
    target = (robot[0]+dx, robot[1]+dy)
    if target in walls: continue
    first = owner(target)
    if first is not None:
        moving, pending = {first}, deque([first])
        blocked = False
        while pending and not blocked:
            x,y = pending.popleft()
            for i in range(scale):
                spot = (x+dx+i,y+dy)
                if spot in walls:
                    blocked = True
                    break
                other = owner(spot)
                if other is not None and other not in moving:
                    moving.add(other)
                    pending.append(other)
        if blocked: continue
        boxes.difference_update(moving)
        boxes.update((x+dx,y+dy) for x,y in moving)
    robot = target
print(sum(x+100*y for x,y in boxes))
