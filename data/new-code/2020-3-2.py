from pathlib import Path
text = Path("input.txt").read_text().strip()
from math import prod
grid = text.splitlines()
def trees(dx,dy):
    return sum(grid[y][(y//dy*dx)%len(grid[y])]=='#' for y in range(dy,len(grid),dy))
print(prod(trees(x,y) for x,y in [(1,1),(3,1),(5,1),(7,1),(1,2)]))
