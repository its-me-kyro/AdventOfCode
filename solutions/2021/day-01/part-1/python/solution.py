# 2021 Day 1 Part 1: Sonar Sweep
# Original story: https://adventofcode.com/2021/day/1
# Problem: Count increases in depth readings.
# Approach: Compare adjacent values.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
nums = [int(line) for line in Path("input.txt").read_text().splitlines() if line.strip()]
print(sum(b > a for a, b in zip(nums, nums[1:])))
