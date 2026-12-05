# 2020 Day 3 Part 1: Toboggan Trajectory
# Original story: https://adventofcode.com/2020/day/3
# Problem: Count trees on slope right 3 down 1.
# Approach: Walk rows with column modulo width.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
from math import prod
grid = text.splitlines()
def trees(dx,dy):
    return sum(grid[y][(y//dy*dx)%len(grid[y])]=='#' for y in range(dy,len(grid),dy))
print(trees(3,1))
