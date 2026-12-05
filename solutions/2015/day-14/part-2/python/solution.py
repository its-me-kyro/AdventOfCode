# 2015 Day 14 Part 2: Reindeer Olympics
# Original story: https://adventofcode.com/2015/day/14
# Problem: Award each second's leaders a point.
# Approach: Simulate times, award all tied leaders, and take maximum score.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import re
import sys

duration = int(sys.argv[2]) if len(sys.argv) == 3 and sys.argv[1] == "--seconds" else 2503
runners = [tuple(map(int, re.findall(r"\d+", line))) for line in Path("input.txt").read_text().splitlines() if line.strip()]

def distance(runner, seconds):
    speed, flight, rest = runner
    cycles, remainder = divmod(seconds, flight + rest)
    return speed * (cycles * flight + min(flight, remainder))

if True:
    scores = [0] * len(runners)
    for t in range(1, duration + 1):
        distances = [distance(runner, t) for runner in runners]
        lead = max(distances)
        for i, amount in enumerate(distances):
            scores[i] += amount == lead
    print(max(scores))
else:
    print(max(distance(runner, duration) for runner in runners))
