# 2018 Day 7 Part 2: The Sum of Its Parts
# Original story: https://adventofcode.com/2018/day/7
# Problem: Find completion time with multiple workers and letter-based durations.
# Approach: Simulate completion events, releasing dependencies and assigning ready tasks.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import sys
PART = 2
text = Path("input.txt").read_text(encoding="utf-8")
import re
from argparse import ArgumentParser

parser = ArgumentParser()
parser.add_argument('--workers', type=int, default=5)
parser.add_argument('--base', type=int, default=60)
options = parser.parse_args()
if options.workers < 1 or options.base < 0:
    parser.error('workers must be positive, base must be nonnegative')
needs = {}
for predecessor, successor in re.findall(r'Step ([A-Z]) must be finished before step ([A-Z]) can begin\.', text):
    needs.setdefault(predecessor, set())
    needs.setdefault(successor, set()).add(predecessor)

done = set()
order = []
active = {}
now = 0
while len(done) < len(needs):
    ready = sorted(task for task, dependencies in needs.items()
                   if task not in done and task not in active and dependencies <= done)
    if PART == 1:
        if not ready:
            raise ValueError('Dependency cycle')
        done.add(ready[0])
        order.append(ready[0])
        continue
    for step in ready[:options.workers-len(active)]:
        active[step] = now + options.base + ord(step) - ord('A') + 1
    if not active:
        raise ValueError('Dependency cycle')
    now = min(active.values())
    for step in list(active):
        if active[step] == now:
            done.add(step)
            del active[step]
print(''.join(order) if PART == 1 else now)
