# 2016 Day 18 Part 1: Like a Rogue
# Original story: https://adventofcode.com/2016/day/18
# Problem: Count safe tiles in 40 rows.
# Approach: Next traps occur when left and right differ; treat boundaries as safe.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from argparse import ArgumentParser
from pathlib import Path

parser = ArgumentParser()
parser.add_argument("--rows", type=int, default=40)
rows = parser.parse_args().rows
line = Path("input.txt").read_text().strip()
if not line or set(line) - {".", "^"} or rows < 1:
    raise SystemExit("Expected a nonempty tile row and a positive row count.")
width = len(line)
mask = (1 << width) - 1
trap = int(line.translate(str.maketrans(".^", "01")), 2)
safe = 0
for _ in range(rows):
    safe += width - trap.bit_count()
    trap = ((trap << 1) ^ (trap >> 1)) & mask
print(safe)
