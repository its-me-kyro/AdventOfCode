# 2016 Day 11 Part 1: Radioisotope Thermoelectric Generators
# Original story: https://adventofcode.com/2016/day/11
# Problem: Move all generators and chips to top floor safely.
# Approach: BFS or A* on canonical sorted generator/chip floor pairs and elevator position; reject unsafe states.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from collections import deque
from itertools import combinations
from pathlib import Path
import argparse
import re

PART = 1
options = argparse.ArgumentParser()
options.add_argument('--extra-pairs', type=int, default=0 if PART == 1 else 2)
given = options.parse_args().extra_pairs
if given < 0:
    raise ValueError('Extra pair count cannot be negative')

def safe(pairs):
    generators = {g for g, m in pairs}
    return all(g == m or m not in generators for g, m in pairs)

def minimum(initial):
    start = 0, tuple(sorted(map(tuple, initial)))
    frontier = deque([(start, 0)])
    seen = {start}
    while frontier:
        (floor, pairs), distance = frontier.popleft()
        if all(g == m == 3 for g, m in pairs):
            return distance
        items = [(i, j) for i, pair in enumerate(pairs) for j, x in enumerate(pair) if x == floor]
        # Sorted pairs identify states equivalent under any renaming of elements.
        for to in (floor - 1, floor + 1):
            if not 0 <= to <= 3:
                continue
            for size in (1, 2):
                for carrying in combinations(items, size):
                    moved = [list(pair) for pair in pairs]
                    for i, j in carrying:
                        moved[i][j] = to
                    if not safe(moved):
                        continue
                    nxt = to, tuple(sorted(map(tuple, moved)))
                    if nxt not in seen:
                        seen.add(nxt)
                        frontier.append((nxt, distance + 1))
    raise ValueError('No sequence of safe elevator moves exists')

lines = [line.lower() for line in Path('input.txt').read_text().splitlines() if line.strip()]
if len(lines) != 4:
    raise ValueError('Expected four floor descriptions')
elements = {}
for floor, line in enumerate(lines):
    for name, kind in re.findall(r'([a-z]+)( generator|-compatible microchip)', line):
        slots = elements.setdefault(name, [-1, -1])
        index = 0 if kind == ' generator' else 1
        if slots[index] >= 0:
            raise ValueError('Repeated item')
        slots[index] = floor
pairs = list(elements.values()) + [[0, 0] for _ in range(given)]
if any(-1 in pair for pair in pairs) or not safe(pairs):
    raise ValueError('Incomplete pairs or unsafe starting state')
print(minimum(pairs))
