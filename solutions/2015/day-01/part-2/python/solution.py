# 2015 Day 1 Part 2: Not Quite Lisp
# Original story: https://adventofcode.com/2015/day/1
# Problem: Find the first basement entry.
# Approach: Scan prefix sums; return the first 1-based index with value -1.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
data = Path("input.txt").read_text().strip()
floor = 0
for i, ch in enumerate(data, start=1):
    floor += 1 if ch == "(" else -1
    if floor == -1:
        print(i)
        break
