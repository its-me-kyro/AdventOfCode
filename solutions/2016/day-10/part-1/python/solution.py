# 2016 Day 10 Part 1: Balance Bots
# Original story: https://adventofcode.com/2016/day/10
# Problem: Identify bot comparing chips 17 and 61.
# Approach: Queue bots with two chips; distribute lower/higher to configured destinations.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from collections import defaultdict, deque
from pathlib import Path
import argparse
import re

PART = 1
options = argparse.ArgumentParser()
options.add_argument('--chips', nargs=2, type=int, default=(17, 61))
args = options.parse_args()
target = tuple(sorted(args.chips))
bots, outputs, routes = defaultdict(list), defaultdict(list), {}
for line in Path('input.txt').read_text().splitlines():
    if not line.strip():
        continue
    start = re.fullmatch(r'value (\d+) goes to bot (\d+)', line)
    if start:
        value, bot = map(int, start.groups())
        bots[bot].append(value)
        continue
    rule = re.fullmatch(r'bot (\d+) gives low to (bot|output) (\d+) and high to (bot|output) (\d+)', line)
    if not rule:
        raise ValueError(f'Unrecognized instruction: {line!r}')
    bot, low_type, low_id, high_type, high_id = rule.groups()
    routes[int(bot)] = ((low_type, int(low_id)), (high_type, int(high_id)))

ready = deque(bot for bot, chips in bots.items() if len(chips) >= 2)
while ready:
    bot = ready.popleft()
    if len(bots[bot]) != 2 or bot not in routes:
        raise ValueError('A ready bot must have exactly two chips and a routing rule')
    low, high = sorted(bots[bot])
    if PART == 1 and (low, high) == target:
        print(bot)
        break
    bots[bot].clear()
    for (kind, destination), chip in zip(routes[bot], (low, high)):
        if kind == 'output':
            outputs[destination].append(chip)
        else:
            bots[destination].append(chip)
            if len(bots[destination]) == 2:
                ready.append(destination)
else:
    if PART == 1:
        raise ValueError('No bot compared the requested chip values')
    if not all(len(outputs[i]) == 1 for i in range(3)):
        raise ValueError('Outputs 0, 1 and 2 must each contain one chip')
    print(outputs[0][0] * outputs[1][0] * outputs[2][0])
