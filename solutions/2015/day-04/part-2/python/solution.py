# 2015 Day 4 Part 2: The Ideal Stocking Stuffer
# Original story: https://adventofcode.com/2015/day/4
# Problem: Require six leading zero hex digits.
# Approach: Repeat the same search with the stricter prefix.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

"""Local Advent of Code hash-prefix puzzle."""
from hashlib import md5
from itertools import count
from pathlib import Path
key = Path('input.txt').read_bytes().strip()
prefix = '0' * (2 + 4)
for i in count(1):
    if md5(key + str(i).encode()).hexdigest().startswith(prefix):
        print(i)
        break
