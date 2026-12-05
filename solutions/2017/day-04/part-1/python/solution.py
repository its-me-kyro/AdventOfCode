# 2017 Day 4 Part 1: High-Entropy Passphrases
# Original story: https://adventofcode.com/2017/day/4
# Problem: Count passphrases with no duplicate words.
# Approach: Compare list length to set size.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
from pathlib import Path
count = 0
for line in Path("input.txt").read_text().splitlines():
    words = line.split()
    keys = words if PART == 1 else ["".join(sorted(w)) for w in words]
    count += bool(words) and len(keys) == len(set(keys))
print(count)
