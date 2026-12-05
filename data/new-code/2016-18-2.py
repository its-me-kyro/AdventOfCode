from argparse import ArgumentParser
from pathlib import Path

parser = ArgumentParser()
parser.add_argument("--rows", type=int, default=400000)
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
