from pathlib import Path
import sys
PART = 1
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
