# 2015 Day 6 Part 2: Probably a Fire Hazard
# Original story: https://adventofcode.com/2015/day/6
# Problem: Sum brightness under increment/decrement/toggle rules.
# Approach: Use integer cells, clamp off to zero, and add two for toggle.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from array import array
from pathlib import Path
import re

PART = 2
SIZE = 1000
command = re.compile(r"(turn on|turn off|toggle) (\d+),(\d+) through (\d+),(\d+)")
grid = bytearray(SIZE * SIZE) if PART == 1 else array("I", [0]) * (SIZE * SIZE)
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    match = command.fullmatch(line.strip())
    if not match:
        raise ValueError(f"Invalid light command: {line}")
    action = match[1]
    x1, y1, x2, y2 = map(int, match.groups()[1:])
    lo_x, hi_x = sorted((x1, x2))
    lo_y, hi_y = sorted((y1, y2))
    if hi_x >= SIZE or hi_y >= SIZE:
        raise ValueError("Light coordinate is outside the grid")
    width = hi_x - lo_x + 1
    # Binary on/off operations can set the whole contiguous row span at once.
    if PART == 1 and action != "toggle":
        fill = bytes([int(action == "turn on")]) * width
        for y in range(lo_y, hi_y + 1):
            start = y * SIZE + lo_x
            grid[start:start + width] = fill
        continue
    for y in range(lo_y, hi_y + 1):
        start = y * SIZE + lo_x
        for index in range(start, start + width):
            if PART == 1:
                grid[index] ^= 1
            elif action == "turn off":
                if grid[index] > 0:
                    grid[index] -= 1
            else:
                grid[index] += 2 if action == "toggle" else 1
print(sum(grid))
