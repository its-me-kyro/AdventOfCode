# 2017 Day 1 Part 2: Inverse Captcha
# Original story: https://adventofcode.com/2017/day/1
# Problem: Match halfway-around digit instead.
# Approach: Use offset n/2 in the same circular comparison.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
s = Path("input.txt").read_text().strip()
n = len(s)
half = n // 2
print(sum(int(s[i]) for i in range(n) if s[i] == s[(i + half) % n]))
