# 2020 Day 5 Part 1: Binary Boarding
# Original story: https://adventofcode.com/2020/day/5
# Problem: Find maximum seat ID.
# Approach: Translate F/L to zero and B/R to one, parse binary.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
ids=sorted(int(s.translate(str.maketrans('FBLR','0101')),2) for s in text.splitlines())
print(max(ids))
