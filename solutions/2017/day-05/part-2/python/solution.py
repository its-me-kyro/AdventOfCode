# 2017 Day 5 Part 2: A Maze of Twisty Trampolines, All Alike
# Original story: https://adventofcode.com/2017/day/5
# Problem: Decrement offsets at least three instead.
# Approach: Apply conditional update before each jump.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
offsets = [int(n) for n in Path("input.txt").read_text().split()]
pos = steps = 0
while 0 <= pos < len(offsets):
    offset = offsets[pos]
    offsets[pos] += -1 if PART == 2 and offset >= 3 else 1
    pos += offset
    steps += 1
print(steps)
