# 2021 Day 6 Part 1: Lanternfish
# Original story: https://adventofcode.com/2021/day/6
# Problem: Find population after 80 days.
# Approach: Track counts by timer; shift buckets and add births to timers six and eight.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
from pathlib import Path
import argparse

parser = argparse.ArgumentParser()
parser.add_argument("--days", type=int, default=80 if PART == 1 else 256)
args = parser.parse_args()
if args.days < 0:
    raise ValueError("Days must be nonnegative")
population = [0]*9
s = Path("input.txt").read_text().strip()
for token in s.split(',') if s else ():
    timer = int(token)
    if not 0 <= timer <= 8:
        raise ValueError("Timer outside 0–8")
    population[timer] += 1
for _ in range(args.days):
    births = population[0]
    population = population[1:]+[births]
    population[6] += births
print(sum(population))
