# 2022 Day 10 Part 1: Cathode-Ray Tube
# Original story: https://adventofcode.com/2022/day/10
# Problem: Sum signal strengths at specified cycles.
# Approach: Track X per cycle; addx takes two cycles then changes X.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

import sys
from pathlib import Path

PART = 1
GLYPHS = {}
x = 1
signal = 0
cycle = 0
dots = []
for line in Path("input.txt").read_text().splitlines():
    fields = line.split()
    if fields == ["noop"]:
        ticks, increment = 1, 0
    elif len(fields) == 2 and fields[0] == "addx":
        ticks, increment = 2, int(fields[1])
    else:
        raise ValueError(f"invalid instruction: {line}")
    for _ in range(ticks):
        if PART == 2 and cycle < 240:
            dots.append("#" if abs(cycle % 40 - x) <= 1 else ".")
        cycle += 1
        if cycle <= 220 and cycle % 40 == 20:
            signal += cycle * x
    x += increment
if PART == 1:
    print(signal)
else:
    rows = ["".join(dots[i:i + 40]) for i in range(0, len(dots), 40)]
    letters = []
    if len(dots) == 240 and "--raster" not in sys.argv[1:]:
        left = None
        for col in range(41):
            lit = col < 40 and any(row[col] == "#" for row in rows)
            if lit and left is None:
                left = col
            if not lit and left is not None:
                letter = GLYPHS.get("\n".join(row[left:col] for row in rows))
                if letter is None:
                    letters.clear()
                    break
                letters.append(letter)
                left = None
    print("".join(letters) if letters else "\n".join(rows))
