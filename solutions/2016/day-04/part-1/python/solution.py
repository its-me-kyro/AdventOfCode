# 2016 Day 4 Part 1: Security Through Obscurity
# Original story: https://adventofcode.com/2016/day/4
# Problem: Sum sector IDs of real rooms.
# Approach: Sort letter frequencies descending then alphabetically; compare checksum.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from collections import Counter
from pathlib import Path
import re

part = 1
total = 0
matches = []
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    match = re.fullmatch(r"([a-z-]+)-(\d+)\[([a-z]{5})\]", line.strip())
    if not match:
        raise ValueError(f"Invalid room entry: {line}")
    name, sector_text, checksum = match.groups()
    counts = Counter(c for c in name if c != "-")
    expected = "".join(sorted(counts, key=lambda c: (-counts[c], c))[:5])
    if expected != checksum:
        continue
    sector = int(sector_text)
    total += sector
    if part == 2:
        revealed = "".join(" " if c == "-" else chr(97 + (ord(c) - 97 + sector) % 26)
                           for c in name)
        if revealed == "northpole object storage":
            matches.append(sector)
if part == 1:
    print(total)
else:
    if len(matches) != 1:
        raise ValueError("Expected exactly one real northpole object storage room")
    print(matches[0])
