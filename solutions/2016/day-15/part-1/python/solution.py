# 2016 Day 15 Part 1: Timing is Everything
# Original story: https://adventofcode.com/2016/day/15
# Problem: Find earliest capsule release satisfying disc alignments.
# Approach: Solve t+i+start congruent to zero modulo each disc size using incremental CRT.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
from math import gcd
import re

discs = []
for line in Path("input.txt").read_text().splitlines():
    if line.strip():
        i, n, t, start = map(int, re.findall(r"-?\d+", line))
        discs.append((i, n, (start - t) % n))
if 1 == 2:
    discs.append((max(i for i, _, _ in discs) + 1, 11, 0))

time, step = 0, 1
for i, size, position in discs:
    target = (-position - i) % size
    shared = gcd(step, size)
    offset = target - time
    if offset % shared:
        raise ValueError("Disc constraints are inconsistent")
    quotient = size // shared
    if quotient > 1:
        time += step * ((offset // shared) * pow(step // shared, -1, quotient) % quotient)
    step *= quotient
print(time)
