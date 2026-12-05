# 2015 Day 9 Part 1: All in a Single Night
# Original story: https://adventofcode.com/2015/day/9
# Problem: Find shortest route visiting every location exactly once.
# Approach: Enumerate permutations or use subset DP keyed by visited set and last city.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import re

PART = 1
distances = {}
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    match = re.fullmatch(r"(\S+) to (\S+) = (\d+)", line.strip())
    if not match:
        raise ValueError(f"Invalid route: {line}")
    left, right, length = match.groups()
    distances.setdefault(left, {})[right] = int(length)
    distances.setdefault(right, {})[left] = int(length)

# A state tracks just the visited set and final city.  The optimal prefix
# for a state can extend to every future state the same way.
cities = list(distances)
bit = {name: 1 << i for i, name in enumerate(cities)}
states = {(bit[city], city): 0 for city in cities}
better = min if PART == 1 else max
for _ in range(1, len(cities)):
    next_states = {}
    for (seen, city), length in states.items():
        for other, edge in distances[city].items():
            if seen & bit[other]:
                continue
            key = (seen | bit[other], other)
            value = length + edge
            next_states[key] = better(next_states.get(key, value), value)
    states = next_states
if not states:
    raise ValueError("No route visits every city exactly once")
print(better(states.values()))
