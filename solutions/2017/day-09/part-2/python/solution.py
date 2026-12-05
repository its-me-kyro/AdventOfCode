# 2017 Day 9 Part 2: Stream Processing
# Original story: https://adventofcode.com/2017/day/9
# Problem: Count uncanceled garbage characters.
# Approach: Increment count only inside garbage excluding terminators and canceled characters.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
depth = score = count = 0
garbage = cancel = False
for c in Path("input.txt").read_text().rstrip("\r\n"):
    if cancel:
        cancel = False
    elif garbage:
        if c == "!":
            cancel = True
        elif c == ">":
            garbage = False
        else:
            count += 1
    elif c == "<":
        garbage = True
    elif c == "{":
        depth += 1
        score += depth
    elif c == "}":
        depth -= 1
print(score if PART == 1 else count)
