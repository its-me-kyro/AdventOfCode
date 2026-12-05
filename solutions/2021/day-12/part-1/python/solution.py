# 2021 Day 12 Part 1: Passage Pathing
# Original story: https://adventofcode.com/2021/day/12
# Problem: Count start-to-end paths visiting small caves at most once.
# Approach: DFS with small-cave visited mask; memoize states if graph has finite paths.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from collections import defaultdict, deque
from pathlib import Path

PART = 1
caves = defaultdict(set)
for line in Path('input.txt').read_text().splitlines():
    if line.strip():
        a,b = line.strip().split('-')
        caves[a].add(b)
        caves[b].add(a)
if 'start' not in caves or 'end' not in caves:
    print(0)
    raise SystemExit
small = {name: 1 << i for i,name in enumerate(sorted(caves)) if name.islower()}
states = [('start',small['start'],PART == 1)]
ids = {states[0]: 0}
edges, reverse = [], [[]]
ends = []
for i,(node,mask,used) in enumerate(states):
    edges.append([])
    if node == 'end':
        ends.append(i)
        continue
    for dest in caves[node]:
        if dest == 'start':
            continue
        bit = small.get(dest,0)
        repeated = bool(mask & bit)
        if repeated and used:
            continue
        state = (dest,mask|bit,used or repeated)
        if state not in ids:
            ids[state] = len(states)
            states.append(state)
            reverse.append([])
        j = ids[state]
        edges[i].append(j)
        reverse[j].append(i)
live = set(ends)
queue = deque(ends)
while queue:
    for i in reverse[queue.popleft()]:
        if i not in live:
            live.add(i)
            queue.append(i)
if 0 not in live:
    print(0)
    raise SystemExit
# Reverse topological order of states which can reach the exit.
waiting = [sum(j in live for j in e) for e in edges]
counts = [int(i in ends) for i in range(len(states))]
queue.extend(ends)
done = 0
while queue:
    j = queue.popleft()
    done += 1
    for i in reverse[j]:
        if i in live:
            counts[i] += counts[j]
            waiting[i] -= 1
            if waiting[i] == 0:
                queue.append(i)
print(counts[0] if done == len(live) else 'infinite')
