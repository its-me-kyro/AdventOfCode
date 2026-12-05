PART = 2
from pathlib import Path
offsets = [int(n) for n in Path("input.txt").read_text().split()]
pos = steps = 0
while 0 <= pos < len(offsets):
    offset = offsets[pos]
    offsets[pos] += -1 if PART == 2 and offset >= 3 else 1
    pos += offset
    steps += 1
print(steps)
