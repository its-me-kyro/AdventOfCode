# 2021 Day 7 Part 1: The Treachery of Whales
# Original story: https://adventofcode.com/2021/day/7
# Problem: Minimize linear alignment fuel.
# Approach: Use median of positions and sum absolute distances.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
from pathlib import Path

positions = sorted(map(int, Path("input.txt").read_text().strip().split(',')))
if PART == 1:
    median = positions[len(positions)//2]
    answer = sum(abs(x-median) for x in positions)
else:
    # The linear term of triangular cost is bounded by half a step in
    # the forward difference, so the optimum is at floor/ceil of the mean.
    mean_floor = sum(positions)//len(positions)
    def cost(p):
        return sum(d*(d+1)//2 for d in (abs(x-p) for x in positions))
    answer = min(cost(p) for p in (mean_floor, mean_floor+1))
print(answer)
