# 2023 Day 25 Part 1: Snowverload
# Original story: https://adventofcode.com/2023/day/25
# Problem: Find product of component sizes after cutting three edges.
# Approach: Use Stoer-Wagner global min-cut or repeated max-flow; verify cut size three.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

"""Compute the exact global cut with sparse Stoer-Wagner contractions."""
from heapq import heappop, heappush
from pathlib import Path

names = set()
edges = set()
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    left, right = line.split(":", 1)
    left = left.strip()
    names.add(left)
    for other in right.split():
        names.add(other)
        if other != left:
            edges.add(tuple(sorted((left, other))))
index = {name: i for i, name in enumerate(sorted(names))}
size = len(index)
if size < 2:
    raise ValueError("graph needs at least two vertices")
adj = [{} for _ in index]
for a, b in edges:
    a, b = index[a], index[b]
    adj[a][b] = adj[b][a] = 1
alive = set(range(size))
group = [1] * size
best = None
product = None
while len(alive) > 1:
    used = set()
    weights = {}
    todo = [(0, min(alive))]
    prev = chosen = -1
    while len(used) < len(alive):
        if not todo:
            raise ValueError("expected a connected graph")
        neg, node = heappop(todo)
        if node in used or -neg != weights.get(node, 0):
            continue
        prev, chosen = chosen, node
        cut = -neg
        used.add(node)
        for nxt, w in adj[node].items():
            if nxt not in used:
                weights[nxt] = weights.get(nxt, 0) + w
                heappush(todo, (-weights[nxt], nxt))
    if best is None or cut < best:
        best = cut
        product = group[chosen] * (size - group[chosen])
    for nxt, w in list(adj[chosen].items()):
        if nxt != prev:
            new = adj[prev].get(nxt, 0) + w
            adj[prev][nxt] = adj[nxt][prev] = new
        del adj[nxt][chosen]
    adj[chosen].clear()
    alive.remove(chosen)
    group[prev] += group[chosen]
if best != 3:
    raise ValueError("expected a global cut of exactly three wires")
print(product)
