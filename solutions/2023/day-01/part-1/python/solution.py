# 2023 Day 1 Part 1: Trebuchet?!
# Original story: https://adventofcode.com/2023/day/1
# Problem: Sum two-digit calibration values from first and last numeric digit.
# Approach: Extract digits per line and combine endpoints.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
total = 0
for line in Path("input.txt").read_text().splitlines():
    digits = [c for c in line if c.isdigit()]
    if digits:
        total += int(digits[0] + digits[-1])
print(total)
