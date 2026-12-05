# 2015 Day 4 Part 1: The Ideal Stocking Stuffer
# Original story: https://adventofcode.com/2015/day/4
# Problem: Find the first integer whose MD5 digest with the secret starts with five zero hex digits.
# Approach: Enumerate nonnegative integers in order and hash secret plus decimal index.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

"""Local Advent of Code hash-prefix puzzle."""
from hashlib import md5
from itertools import count
from pathlib import Path
key = Path('input.txt').read_bytes().strip()
prefix = '0' * (1 + 4)
for i in count(1):
    if md5(key + str(i).encode()).hexdigest().startswith(prefix):
        print(i)
        break
