# 2016 Day 19 Part 1: An Elephant Named Joseph
# Original story: https://adventofcode.com/2016/day/19
# Problem: Find survivor when removing next elf in circle.
# Approach: Use Josephus formula 2(n-largest power of 2)+1.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path

n = int(Path("input.txt").read_text())
if n < 1:
    raise SystemExit("The circle must contain at least one elf.")
if 1 == 1:
    power = 1 << (n.bit_length() - 1)
    winner = 2 * (n - power) + 1
else:
    power = 1
    while power * 3 <= n:
        power *= 3
    if n == power:
        winner = n
    elif n <= power * 2:
        winner = n - power
    else:
        winner = power + 2 * (n - 2 * power)
print(winner)
