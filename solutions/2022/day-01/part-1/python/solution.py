# 2022 Day 1 Part 1: Calorie Counting
# Original story: https://adventofcode.com/2022/day/1
# Problem: Find highest elf calorie total.
# Approach: Split groups at blank lines and sum each.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
blocks = Path("input.txt").read_text().strip().split("\n\n")
elves = [sum(int(x) for x in block.splitlines()) for block in blocks]
print(max(elves))
