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
