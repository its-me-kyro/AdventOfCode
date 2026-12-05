# 2015 Day 18 Part 1: Like a GIF For Your Yard
# Original story: https://adventofcode.com/2015/day/18
# Problem: Simulate lights for 100 steps.
# Approach: Apply eight-neighbor cellular automaton rules synchronously.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import sys

steps = int(sys.argv[2]) if len(sys.argv) > 2 and sys.argv[1] == '--steps' else 100
grid = [[c == '#' for c in line.strip()] for line in Path('input.txt').read_text().splitlines() if line.strip()]
height, width = len(grid), len(grid[0])
corners = {(0, 0), (0, width - 1), (height - 1, 0), (height - 1, width - 1)} if 1 == 2 else set()

def enforce(board):
    for y, x in corners:
        board[y][x] = True

enforce(grid)
for _ in range(steps):
    new = [[False] * width for _ in range(height)]
    for y in range(height):
        for x in range(width):
            count = sum(grid[dy][dx] for dy in range(max(0, y - 1), min(height, y + 2))
                        for dx in range(max(0, x - 1), min(width, x + 2)) if (dy, dx) != (y, x))
            new[y][x] = count == 3 or (grid[y][x] and count == 2)
    enforce(new)
    grid = new
print(sum(map(sum, grid)))
