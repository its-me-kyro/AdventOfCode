# 2024 Day 20 Part 1: Race Condition
# Original story: https://adventofcode.com/2024/day/20
# Problem: Count shortcuts up to two steps saving threshold time.
# Approach: BFS distances from start/end; enumerate endpoints within Manhattan radius and compare total cost.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from collections import deque
from pathlib import Path
import argparse

PART = 1
cli = argparse.ArgumentParser()
cli.add_argument('--saving', type=int, default=100)
goal = cli.parse_args().saving
grid = Path('input.txt').read_text().splitlines()
open_cells = {(r,c) for r,row in enumerate(grid) for c,tile in enumerate(row) if tile != '#'}
start, = ((r,c) for r,row in enumerate(grid) for c,tile in enumerate(row) if tile == 'S')
end, = ((r,c) for r,row in enumerate(grid) for c,tile in enumerate(row) if tile == 'E')

def distances(src):
    distance = {src:0}
    queue = deque([src])
    while queue:
        r,c = queue.popleft()
        for nxt in ((r+1,c),(r-1,c),(r,c+1),(r,c-1)):
            if nxt in open_cells and nxt not in distance:
                distance[nxt] = distance[r,c]+1
                queue.append(nxt)
    return distance

before, after = distances(start), distances(end)
if end not in before:
    raise ValueError('no ordinary route from S to E')
limit = 2 if PART == 1 else 20
moves = [(i,j,abs(i)+abs(j)) for i in range(-limit,limit+1)
         for j in range(abs(i)-limit,limit-abs(i)+1) if i or j]
bound = before[end]-goal
print(sum(1 for (r,c),d in before.items() if d < bound
          for i,j,k in moves if (r+i,c+j) in after and d+k+after[r+i,c+j] <= bound))
