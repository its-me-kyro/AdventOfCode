# 2016 Day 16 Part 1: Dragon Checksum
# Original story: https://adventofcode.com/2016/day/16
# Problem: Generate disk data and checksum for size 272.
# Approach: Expand with reverse complemented suffix; trim and reduce equal bit pairs until odd length.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import argparse

args = argparse.ArgumentParser()
args.add_argument("--size", type=int, default=272)
size = args.parse_args().size
seed = Path("input.txt").read_text().strip()
if size <= 0 or not seed or set(seed) - {"0", "1"}:
    raise ValueError("Expected binary seed and positive disk size")

lengths = [len(seed)]
while lengths[-1] < size:
    lengths.append(lengths[-1] * 2 + 1)
base = [0]
for digit in seed:
    base.append(base[-1] ^ int(digit))

def prefix(level, count):
    if level == 0:
        return base[count]
    n = lengths[level - 1]
    if count <= n:
        return prefix(level - 1, count)
    tail = count - n - 1
    # First prefix of flipped reverse corresponds to a suffix of the old data.
    return prefix(level - 1, n - tail) ^ (tail % 2)

block = size & -size
previous = 0
answer = []
for end in range(block, size + 1, block):
    current = prefix(len(lengths) - 1, end)
    answer.append(str(current ^ previous ^ int(block > 1)))
    previous = current
print("".join(answer))
