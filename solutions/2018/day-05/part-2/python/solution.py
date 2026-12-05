# 2018 Day 5 Part 2: Alchemical Reduction
# Original story: https://adventofcode.com/2018/day/5
# Problem: Find shortest after removing one unit type.
# Approach: Filter each letter case-insensitively and rerun stack.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import sys
PART = 2
text = Path("input.txt").read_text(encoding="utf-8")
from string import ascii_lowercase

polymer = text.strip()

def reduce_without(omit=None):
    stack = []
    for unit in polymer:
        if unit.lower() == omit:
            continue
        if stack and unit == stack[-1].swapcase():
            stack.pop()
        else:
            stack.append(unit)
    return len(stack)

print(reduce_without() if PART == 1 else min(map(reduce_without, ascii_lowercase)))
