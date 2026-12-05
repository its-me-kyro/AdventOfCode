from pathlib import Path
text = Path("input.txt").read_text().strip()
from math import prod
grid = text.splitlines()
def trees(dx,dy):
    return sum(grid[y][(y//dy*dx)%len(grid[y])]=='#' for y in range(dy,len(grid),dy))
print(trees(3,1))
