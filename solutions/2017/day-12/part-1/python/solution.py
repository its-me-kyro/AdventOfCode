# 2017 Day 12 Part 1: Digital Plumber
# Original story: https://adventofcode.com/2017/day/12
# Problem: Find size of component containing zero.
# Approach: Build adjacency and BFS from zero.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
from collections import defaultdict
edges = defaultdict(set)
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    left, right = line.split("<->")
    node = int(left)
    edges[node]
    for dest in map(int, filter(str.strip, right.split(","))):
        edges[node].add(dest)
        edges[dest].add(node)

def walk(start, seen):
    seen.add(start)
    todo = [start]
    while todo:
        node = todo.pop()
        for next_node in edges[node] - seen:
            seen.add(next_node)
            todo.append(next_node)

seen = set()
if 1 == 1:
    if 0 in edges:
        walk(0,seen)
    print(len(seen))
else:
    groups = 0
    for node in edges:
        if node not in seen:
            walk(node,seen)
            groups += 1
    print(groups)
