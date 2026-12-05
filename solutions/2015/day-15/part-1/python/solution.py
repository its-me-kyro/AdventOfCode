# 2015 Day 15 Part 1: Science for Hungry People
# Original story: https://adventofcode.com/2015/day/15
# Problem: Optimize cookie score using 100 teaspoons.
# Approach: Enumerate integer compositions of 100; clamp four property totals to zero then multiply.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from math import prod
from pathlib import Path
import re

exact_calories = 1 == 2
ingredients = [tuple(map(int, re.findall(r'-?\d+', line.split(':', 1)[1])))
               for line in Path('input.txt').read_text().splitlines() if line.strip()]

def best(index, remaining, totals):
    row = ingredients[index]
    if index == len(ingredients) - 1:
        score = [value + remaining * change for value, change in zip(totals, row)]
        if exact_calories and score[-1] != 500:
            return 0
        return prod(max(0, n) for n in score[:4])
    return max(best(index + 1, remaining - amount,
                    [value + amount * change for value, change in zip(totals, row)])
               for amount in range(remaining + 1))

print(best(0, 100, [0] * 5))
