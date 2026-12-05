# 2017 Day 1 Part 1: Inverse Captcha
# Original story: https://adventofcode.com/2017/day/1
# Problem: Sum circular digits matching their successor.
# Approach: Compare each digit to index (i+1)%n.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
s = Path("input.txt").read_text().strip()
n = len(s)
print(sum(int(s[i]) for i in range(n) if s[i] == s[(i + 1) % n]))
