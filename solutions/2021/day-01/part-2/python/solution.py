# 2021 Day 1 Part 2: Sonar Sweep
# Original story: https://adventofcode.com/2021/day/1
# Problem: Count increases of three-value sliding sums.
# Approach: Compare value i with i-3, since other terms cancel.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
nums = [int(line) for line in Path("input.txt").read_text().splitlines() if line.strip()]
windows = [a + b + c for a, b, c in zip(nums, nums[1:], nums[2:])]
print(sum(b > a for a, b in zip(windows, windows[1:])))
