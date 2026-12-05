# 2018 Day 4 Part 1: Repose Record
# Original story: https://adventofcode.com/2018/day/4
# Problem: Find sleepiest guard times most slept minute.
# Approach: Sort events and accumulate per-guard minute histograms.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import sys
PART = 1
text = Path("input.txt").read_text(encoding="utf-8")
from collections import defaultdict
import re

minutes = defaultdict(lambda: [0] * 60)
guard = start = None
for line in sorted(text.splitlines()):
    if not line.strip():
        continue
    minute = int(line[15:17])
    event = line[19:]
    if event.startswith('Guard #'):
        guard = int(re.search(r'#(\d+)', event)[1])
    elif event == 'falls asleep':
        start = minute
    elif event == 'wakes up':
        for m in range(start, minute):
            minutes[guard][m] += 1
    else:
        raise ValueError(f'Unrecognized entry: {line}')
if not minutes:
    print(0)
else:
    ids = sorted(minutes)
    by_total = lambda g: sum(minutes[g])
    by_peak = lambda g: max(minutes[g])
    best = max(ids, key=by_total if PART == 1 else by_peak)
    print(best * max(range(60), key=minutes[best].__getitem__))
