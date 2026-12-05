# 2015 Day 20 Part 2: Infinite Elves and Infinite Houses
# Original story: https://adventofcode.com/2015/day/20
# Problem: Elves contribute 11e to only first 50 houses.
# Approach: Limit each sieve loop to 50 multiples and increase search bound if necessary.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

"""Find the first house meeting the gift threshold."""
from array import array
from pathlib import Path
target = int(Path('input.txt').read_text())
limited = 2 == 2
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
