# 2017 Day 4 Part 2: High-Entropy Passphrases
# Original story: https://adventofcode.com/2017/day/4
# Problem: Reject anagram duplicates.
# Approach: Canonicalize each word by sorted letters before set comparison.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
count = 0
for line in Path("input.txt").read_text().splitlines():
    words = line.split()
    keys = words if PART == 1 else ["".join(sorted(w)) for w in words]
    count += bool(words) and len(keys) == len(set(keys))
print(count)
