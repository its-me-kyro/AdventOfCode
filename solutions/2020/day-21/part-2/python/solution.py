# 2020 Day 21 Part 2: Allergen Assessment
# Original story: https://adventofcode.com/2020/day/21
# Problem: Find canonical dangerous ingredient list.
# Approach: Solve unique allergen-to-ingredient matching and sort by allergen.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
from collections import Counter
counts=Counter(); candidates={}
for line in text.splitlines():
    ingredients,allergens=line[:-1].split(' (contains ');food=set(ingredients.split());counts.update(ingredients.split())
    for a in allergens.split(', '):candidates[a]=candidates.get(a,food)&food
def match(todo,used):
    if not todo:return {}
    a=min(todo,key=lambda a:len(candidates[a]-used))
    for i in sorted(candidates[a]-used):
        rest=match(todo-{a},used|{i})
        if rest is not None:return {a:i,**rest}
    return None
m=match(set(candidates),set());print(','.join(m[a] for a in sorted(m)))
