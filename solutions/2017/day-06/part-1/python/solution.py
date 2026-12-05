# 2017 Day 6 Part 1: Memory Reallocation
# Original story: https://adventofcode.com/2017/day/6
# Problem: Count redistributions before a bank configuration repeats.
# Approach: Track tuple states; redistribute max bank to following positions with lowest-index tie break.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
from pathlib import Path
banks = [int(n) for n in Path("input.txt").read_text().split()]
if not banks or any(n < 0 for n in banks):
    raise ValueError("Expected a nonempty list of nonnegative bank sizes")
seen = {}
step = 0
while tuple(banks) not in seen:
    seen[tuple(banks)] = step
    i = max(range(len(banks)), key=banks.__getitem__)
    blocks, banks[i] = banks[i], 0
    quotient, remainder = divmod(blocks, len(banks))
    banks = [n + quotient for n in banks]
    for j in range(1, remainder + 1):
        banks[(i + j) % len(banks)] += 1
    step += 1
print(step if PART == 1 else step - seen[tuple(banks)])
