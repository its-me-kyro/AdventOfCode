# 2021 Day 14 Part 1: Extended Polymerization
# Original story: https://adventofcode.com/2021/day/14
# Problem: Find element frequency spread after ten steps.
# Approach: Count adjacent pairs and expand each pair into two; count inserted elements.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from collections import Counter
from pathlib import Path
import re

PART = 1
lines = [s.strip() for s in Path('input.txt').read_text().splitlines() if s.strip()]
if not lines or not re.fullmatch(r'[A-Z]+',lines[0]):
    raise ValueError('Expected a polymer template')
polymer = lines[0]
rules = {}
for line in lines[1:]:
    m = re.fullmatch(r'([A-Z]{2})\s*->\s*([A-Z])',line)
    if not m or (m[1] in rules and rules[m[1]] != m[2]):
        raise ValueError('Invalid or conflicting insertion rule')
    rules[m[1]] = m[2]
pairs = Counter(a+b for a,b in zip(polymer,polymer[1:]))
chars = Counter(polymer)
for _ in range(10 if PART == 1 else 40):
    next_pairs = Counter()
    for pair,n in pairs.items():
        if pair not in rules:
            next_pairs[pair] += n
        else:
            c = rules[pair]
            chars[c] += n
            next_pairs[pair[0]+c] += n
            next_pairs[c+pair[1]] += n
    pairs = next_pairs
print(max(chars.values()) - min(chars.values()))
