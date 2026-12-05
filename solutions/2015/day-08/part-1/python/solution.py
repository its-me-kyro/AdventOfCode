# 2015 Day 8 Part 1: Matchsticks
# Original story: https://adventofcode.com/2015/day/8
# Problem: Compare literal length with decoded string length.
# Approach: Scan escapes for quotes, backslashes and hex bytes; subtract decoded length.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path

PART = 1

def difference(line):
    if PART == 2:
        return 2 + sum(c in ('"', "\\") for c in line)
    # The enclosing quotes count only in the source. Every legal escape
    # encodes one character, regardless of the length of its spelling.
    decoded = 0
    i = 1
    while i < len(line) - 1:
        if line[i] != "\\":
            i += 1
        elif line[i + 1] == "x":
            i += 4
        else:
            i += 2
        decoded += 1
    return len(line) - decoded

print(sum(difference(line.strip()) for line in Path("input.txt").read_text().splitlines() if line.strip()))
