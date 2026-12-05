# 2018 Day 1 Part 2: Chronal Calibration
# Original story: https://adventofcode.com/2018/day/1
# Problem: Find first repeated cumulative frequency.
# Approach: Cycle changes from zero and maintain a seen set.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
nums = [int(line) for line in Path("input.txt").read_text().splitlines() if line.strip()]
seen = {0}
freq = 0
while True:
    for n in nums:
        freq += n
        if freq in seen:
            print(freq)
            raise SystemExit
        seen.add(freq)
