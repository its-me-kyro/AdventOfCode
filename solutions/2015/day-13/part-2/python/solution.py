# 2015 Day 13 Part 2: Knights of the Dinner Table
# Original story: https://adventofcode.com/2015/day/13
# Problem: Include a neutral extra guest.
# Approach: Add zero-weight edges to self and repeat.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from itertools import permutations
from pathlib import Path

edges = {}
people = set()
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    row = line.rstrip(".").split()
    a, b = row[0], row[-1]
    amount = int(row[3]) * (1 if row[2] == "gain" else -1)
    people.update((a, b))
    edges[a, b] = amount
if True:
    people.add(None)
people = list(people)

def score(order):
    return sum(edges.get((a, b), 0) + edges.get((b, a), 0)
               for a, b in zip(order, order[1:] + order[:1]))

print(max((score((people[0],) + tail) for tail in permutations(people[1:])), default=0) if people else 0)
