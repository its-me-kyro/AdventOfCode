# 2018 Day 1 Part 1: Chronal Calibration
# Original story: https://adventofcode.com/2018/day/1
# Problem: Sum frequency changes.
# Approach: Sum signed integers.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
nums = [int(line) for line in Path("input.txt").read_text().splitlines() if line.strip()]
print(sum(nums))
