# 2020 Day 1 Part 1: Report Repair
# Original story: https://adventofcode.com/2020/day/1
# Problem: Find two entries totaling 2020 and multiply.
# Approach: Scan values using complement hash set.
# Provenance: Corrected implementation; original retained in source-original
# Version: 26.5.1

from pathlib import Path
seen=set()
for n in map(int,Path('input.txt').read_text().split()):
    if 2020-n in seen:
        print(n*(2020-n));break
    seen.add(n)
