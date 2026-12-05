# 2015 Day 25 Part 1: Let It Snow
# Original story: https://adventofcode.com/2015/day/25
# Problem: Find code at a specified diagonal grid coordinate.
# Approach: Compute its diagonal sequence index and use modular exponentiation of the multiplier.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

import re
from pathlib import Path

text = Path("input.txt").read_text()
match = re.search(r"row\s+(\d+)\s*,?\s*column\s+(\d+)", text, re.I)
if not match:
    match = re.fullmatch(r"\s*(\d+)[,\s]+(\d+)\s*", text)
if not match:
    raise ValueError("expected row and column")
row, column = map(int, match.groups())
if min(row, column) < 1:
    raise ValueError("coordinates are 1-based")
d = row + column - 2
exponent = d*(d+1)//2 + column - 1
modulus = 33554393
print(20151125*pow(252533, exponent, modulus)%modulus)
