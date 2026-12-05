# 2024 Day 25 Part 1: Code Chronicle
# Original story: https://adventofcode.com/2024/day/25
# Problem: Count compatible lock/key profiles.
# Approach: Convert schematics to column heights and count pairs whose sums fit interior height.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import re

def solve(raw):
    blocks = re.split(r'\n\s*\n', raw.strip()) if raw.strip() else []
    locks, keys = [], []
    dimensions = None
    for block in blocks:
        rows = [line.strip() for line in block.splitlines()]
        h, w = len(rows), len(rows[0])
        if h < 3 or not w or any(len(line) != w or set(line) - {'.', '#'} for line in rows):
            raise ValueError('invalid schematic')
        if dimensions is not None and dimensions != (h, w):
            raise ValueError('schematic sizes must match')
        dimensions = (h, w)
        is_lock = rows[0] == '#' * w and rows[-1] == '.' * w
        is_key = rows[0] == '.' * w and rows[-1] == '#' * w
        if not (is_lock or is_key):
            raise ValueError('expected one filled edge and one empty edge')
        sequence = rows if is_lock else rows[::-1]
        for x in range(w):
            if any(sequence[y][x] == '.' and sequence[y+1][x] == '#' for y in range(h-1)):
                raise ValueError('schematic pin is not contiguous')
        profile = tuple(col.count('#') - 1 for col in zip(*rows))
        (locks if is_lock else keys).append(profile)
    if dimensions is None:
        return 0
    depth = dimensions[0] - 2
    return sum(all(a + b <= depth for a, b in zip(lock, key)) for lock in locks for key in keys)

if __name__ == '__main__':
    print(solve(Path('input.txt').read_text()))
