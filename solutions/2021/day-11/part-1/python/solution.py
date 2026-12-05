# 2021 Day 11 Part 1: Dumbo Octopus
# Original story: https://adventofcode.com/2021/day/11
# Problem: Count flashes in 100 steps.
# Approach: Increment all, queue cells above nine, propagate once per cell then reset flashed cells.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from collections import deque
from pathlib import Path

PART = 1
rows = [r.strip() for r in Path('input.txt').read_text().splitlines() if r.strip()]
if not rows or any(len(r) != len(rows[0]) or any(c not in '0123456789' for c in r) for r in rows):
    raise ValueError('Expected a nonempty rectangular digit grid')
h, w = len(rows), len(rows[0])
grid = list(map(int, ''.join(rows)))
neighbors = [[yy*w+xx for yy in range(max(0,y-1), min(h,y+2))
              for xx in range(max(0,x-1), min(w,x+2)) if (yy,xx) != (y,x)]
             for y in range(h) for x in range(w)]
seen = set()
total = step = 0
while PART == 2 or step < 100:
    if PART == 2:
        state = tuple(grid)
        if state in seen:
            print(-1)
            break
        seen.add(state)
    step += 1
    grid = [v + 1 for v in grid]
    queue = deque(i for i,v in enumerate(grid) if v == 10)
    flashed = []
    while queue:
        i = queue.popleft()
        flashed.append(i)
        for j in neighbors[i]:
            grid[j] += 1
            if grid[j] == 10:
                queue.append(j)
    for i in flashed:
        grid[i] = 0
    total += len(flashed)
    if PART == 2 and len(flashed) == len(grid):
        print(step)
        break
else:
    print(total)
