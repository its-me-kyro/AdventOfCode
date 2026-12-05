# 2024 Day 1 Part 2: Historian Hysteria
# Original story: https://adventofcode.com/2024/day/1
# Problem: Calculate similarity score.
# Approach: Count right-column frequencies and sum each left value times its frequency.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from collections import Counter
from pathlib import Path
left, right = [], []
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    a, b = line.split()
    left.append(int(a))
    right.append(int(b))
counts = Counter(right)
print(sum(a * counts[a] for a in left))
