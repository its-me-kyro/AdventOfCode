# 2017 Day 7 Part 2: Recursive Circus
# Original story: https://adventofcode.com/2017/day/7
# Problem: Find corrected weight of unbalanced node.
# Approach: Postorder subtree sums; descend into odd-weight child and adjust its own weight.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
import re

nodes = {}
parents = {}
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    m = re.fullmatch(r"\s*(\w+)\s+\((\d+)\)(?:\s*->\s*(.*?))?\s*", line)
    if not m or m[1] in nodes:
        raise ValueError("Invalid or repeated node")
    children = [s.strip() for s in m[3].split(",")] if m[3] else []
    nodes[m[1]] = int(m[2]), children
    for child in children:
        if child in parents:
            raise ValueError("Two parents for one node")
        parents[child] = m[1]
roots = nodes.keys() - parents.keys()
if len(roots) != 1:
    raise ValueError("Expected one root")
root = next(iter(roots))
order = [root]
visited = {root}
for name in order:
    for child in nodes[name][1]:
        if child not in nodes or child in visited:
            raise ValueError("Invalid tree")
        visited.add(child)
        order.append(child)
if visited != nodes.keys():
    raise ValueError("Disconnected tree")
if PART == 1:
    print(root)
else:
    total, bad = {}, {}
    for name in reversed(order):
        weight, children = nodes[name]
        sums = [total[c] for c in children]
        total[name] = weight + sum(sums)
        bad[name] = sum(bad[c] for c in children) + (len(set(sums)) > 1)
    # Descending along each branch accumulates one compatible delta, if any.
    # Changing the selected node cannot repair any imbalance inside its subtree.
    agenda = [(root, None)]
    solutions = []
    while agenda:
        name, needed = agenda.pop()
        weight, children = nodes[name]
        if needed not in (None, 0) and bad[name] == 0 and weight + needed >= 0:
            solutions.append((name, weight + needed))
        sums = {}
        for c in children:
            sums[total[c]] = sums.get(total[c], 0) + 1
        bad_children = sum(bad[c] for c in children)
        for c in children:
            if bad_children != bad[c]:
                continue
            if len(children) == 1:
                agenda.append((c, needed))
                continue
            own = total[c]
            if len(sums) > 2 or (len(sums) == 2 and sums[own] > 1):
                continue
            other = next((t for t in sums if t != own), own)
            delta = other - own
            if delta and (needed is None or needed == delta):
                agenda.append((c, delta))
    if len(solutions) != 1:
        raise ValueError(f"Expected one correction, found {len(solutions)}")
    print(solutions[0][1])
