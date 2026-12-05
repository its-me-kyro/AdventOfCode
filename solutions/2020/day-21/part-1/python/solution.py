# 2020 Day 21 Part 1: Allergen Assessment
# Original story: https://adventofcode.com/2020/day/21
# Problem: Count safe ingredient occurrences.
# Approach: Intersect ingredient sets across foods naming each allergen; exclude union of candidates.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
from collections import Counter
counts=Counter(); candidates={}
for line in text.splitlines():
    ingredients,allergens=line[:-1].split(' (contains ');food=set(ingredients.split());counts.update(ingredients.split())
    for a in allergens.split(', '):candidates[a]=candidates.get(a,food)&food
print(sum(n for i,n in counts.items() if i not in set.union(*candidates.values())))
