# 2015 Day 17 Part 2: No Such Thing as Too Much
# Original story: https://adventofcode.com/2015/day/17
# Problem: Count solutions using the fewest containers.
# Approach: Track counts by number chosen and return the first nonzero bucket.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import sys

target = int(sys.argv[2]) if len(sys.argv) > 2 and sys.argv[1] == '--liters' else 150
sizes = list(map(int, Path('input.txt').read_text().split()))
ways = [[0] * (len(sizes) + 1) for _ in range(target + 1)]
ways[0][0] = 1
# Traverse backward, so each physical container is used at most once.
for i, capacity in enumerate(sizes, 1):
    for volume in range(target, capacity - 1, -1):
        for count in range(i, 0, -1):
            ways[volume][count] += ways[volume - capacity][count - 1]
answers = ways[target]
print(sum(answers) if 2 == 1 else next((n for n in answers if n), 0))
