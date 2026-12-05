from pathlib import Path
text = Path("input.txt").read_text().strip()
from collections import Counter
counts=Counter(); candidates={}
for line in text.splitlines():
    ingredients,allergens=line[:-1].split(' (contains ');food=set(ingredients.split());counts.update(ingredients.split())
    for a in allergens.split(', '):candidates[a]=candidates.get(a,food)&food
print(sum(n for i,n in counts.items() if i not in set.union(*candidates.values())))
