# 2015 Day 20 Part 1: Infinite Elves and Infinite Houses
# Original story: https://adventofcode.com/2015/day/20
# Problem: Find first house receiving enough presents.
# Approach: Sieve divisors: elf e contributes 10e to every multiple; find first threshold hit.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

"""Find the first house meeting the gift threshold."""
from array import array
from pathlib import Path
target = int(Path('input.txt').read_text())
limited = 1 == 2
factor = 11 if limited else 10
# A house receives gifts from its own elf, so this ceiling is sufficient.
limit = max(1, (target + factor - 1) // factor)
gifts = array('Q', [0]) * (limit + 1)
for elf in range(1, limit + 1):
    stop = min(limit, elf * 50) if limited else limit
    amount = factor * elf
    for house in range(elf, stop + 1, elf):
        gifts[house] += amount
print(next(h for h in range(1, limit + 1) if gifts[h] >= target))
