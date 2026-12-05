# 2021 Day 2 Part 2: Dive!
# Original story: https://adventofcode.com/2021/day/2
# Problem: Track aim and change depth when moving forward.
# Approach: Update aim on down/up and depth += aim*forward distance.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
h = depth = aim = 0
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    cmd, n = line.split()
    n = int(n)
    if cmd == "forward":
        h += n
        depth += aim * n
    elif cmd == "down":
        aim += n
    else:
        aim -= n
print(h * depth)
