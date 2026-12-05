# 2023 Day 15 Part 2: Lens Library
# Original story: https://adventofcode.com/2023/day/15
# Problem: Compute lens focusing power.
# Approach: Maintain 256 ordered boxes; remove or update/append by label, sum indexed focal powers.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
def h(s):
    v = 0
    for c in s: v = ((v + ord(c)) * 17) % 256
    return v

steps = Path("input.txt").read_text().replace("\n","").split(",")
if PART == 1:
    print(sum(map(h, steps)))
else:
    boxes = [{} for _ in range(256)]  # dicts preserve insertion order
    for step in steps:
        if step.endswith("-"):
            label = step[:-1]
            boxes[h(label)].pop(label, None)
        else:
            label, focal = step.split("=")
            boxes[h(label)][label] = int(focal)
    print(sum(b * slot * focal for b, box in enumerate(boxes, 1)
              for slot, focal in enumerate(box.values(), 1)))
