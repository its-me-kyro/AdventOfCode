# 2021 Day 2 Part 1: Dive!
# Original story: https://adventofcode.com/2021/day/2
# Problem: Compute horizontal position times depth.
# Approach: Apply forward/down/up updates.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
h = depth = 0
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    cmd, n = line.split()
    n = int(n)
    if cmd == "forward":
        h += n
    elif cmd == "down":
        depth += n
    else:
        depth -= n
print(h * depth)
