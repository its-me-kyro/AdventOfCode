# 2016 Day 13 Part 1: A Maze of Twisty Little Cubicles
# Original story: https://adventofcode.com/2016/day/13
# Problem: Find shortest path to target in formula-generated maze.
# Approach: Use BFS over nonnegative coordinates; determine open cells by parity of formula bit count.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from collections import deque
from pathlib import Path
import argparse

PART = 1
options = argparse.ArgumentParser()
options.add_argument('--target', nargs=2, type=int, default=(31, 39))
options.add_argument('--steps', type=int, default=50)
args = options.parse_args()
favorite = int(Path('input.txt').read_text())
start, goal = (1, 1), tuple(args.target)
if favorite < 0 or args.steps < 0 or min(goal) < 0:
    raise ValueError('The favorite number, target, and step limit must be nonnegative')

def open_at(x, y):
    return (x*x+3*x+2*x*y+y+y*y+favorite).bit_count() % 2 == 0

if not open_at(*start) or (PART == 1 and not open_at(*goal)):
    raise ValueError('Start or requested target is a wall')
queue = deque([(start, 0)])
seen = {start}
while queue:
    (x, y), distance = queue.popleft()
    if PART == 1 and (x, y) == goal:
        print(distance)
        break
    if PART == 2 and distance == args.steps:
        continue
    for nx, ny in ((x-1,y),(x+1,y),(x,y-1),(x,y+1)):
        if nx >= 0 and ny >= 0 and (nx,ny) not in seen and open_at(nx,ny):
            seen.add((nx,ny))
            queue.append(((nx,ny), distance+1))
else:
    if PART == 1:
        raise ValueError('Target is unreachable')
    print(len(seen))
