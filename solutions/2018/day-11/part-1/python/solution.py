# 2018 Day 11 Part 1: Chronal Charge
# Original story: https://adventofcode.com/2018/day/11
# Problem: Find 3x3 square with greatest power.
# Approach: Compute cell power and summed-area table, scan squares.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path

PART = 1
serial = int(Path("input.txt").read_text())
n = 300
sat = [[0]*(n+1) for _ in range(n+1)]
for y in range(1,n+1):
    row_sum = 0
    for x in range(1,n+1):
        rack = x + 10
        row_sum += ((rack*y + serial)*rack // 100) % 10 - 5
        sat[y][x] = sat[y-1][x] + row_sum
best = None
for size in ([3] if PART == 1 else range(1,n+1)):
    for y in range(n+1-size):
        top, bottom = sat[y], sat[y+size]
        left = [bottom[x]-top[x] for x in range(n+1)]
        for x in range(n+1-size):
            score = left[x+size]-left[x]
            if best is None or score > best[0]:
                best = score, x+1, y+1, size
print(",".join(map(str,best[1:3] if PART == 1 else best[1:])))
