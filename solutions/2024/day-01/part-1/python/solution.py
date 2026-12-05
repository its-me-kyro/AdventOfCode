# 2024 Day 1 Part 1: Historian Hysteria
# Original story: https://adventofcode.com/2024/day/1
# Problem: Sum distances between sorted location lists.
# Approach: Sort each column and sum paired absolute differences.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
left, right = [], []
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    a, b = line.split()
    left.append(int(a))
    right.append(int(b))
left.sort()
right.sort()
print(sum(abs(a - b) for a, b in zip(left, right)))
