# 2018 Day 8 Part 2: Memory Maneuver
# Original story: https://adventofcode.com/2018/day/8
# Problem: Compute root value.
# Approach: Leaves sum metadata; parents use metadata as one-based child references.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import sys
PART = 2
text = Path("input.txt").read_text(encoding="utf-8")
from dataclasses import dataclass, field

numbers = iter(map(int, text.split()))

@dataclass
class Frame:
    remaining: int
    metadata_count: int
    child_values: list[int] = field(default_factory=list)

def header():
    children, metadata = next(numbers), next(numbers)
    if children < 0 or metadata < 0:
        raise ValueError('Invalid tree header')
    return Frame(children, metadata)

todo = [header()]
metadata_sum = root_value = 0
while todo:
    node = todo[-1]
    if node.remaining:
        node.remaining -= 1
        todo.append(header())
        continue
    value = 0
    for _ in range(node.metadata_count):
        entry = next(numbers)
        metadata_sum += entry
        if not node.child_values:
            value += entry
        elif 1 <= entry <= len(node.child_values):
            value += node.child_values[entry - 1]
    todo.pop()
    if todo:
        todo[-1].child_values.append(value)
    else:
        root_value = value
if next(numbers, None) is not None:
    raise ValueError('Extra tree data')
print(metadata_sum if PART == 1 else root_value)
