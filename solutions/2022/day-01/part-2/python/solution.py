# 2022 Day 1 Part 2: Calorie Counting
# Original story: https://adventofcode.com/2022/day/1
# Problem: Sum three highest totals.
# Approach: Sort totals or keep a size-three heap.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
blocks = Path("input.txt").read_text().strip().split("\n\n")
elves = sorted(sum(int(x) for x in block.splitlines()) for block in blocks)
print(sum(elves[-3:]))
