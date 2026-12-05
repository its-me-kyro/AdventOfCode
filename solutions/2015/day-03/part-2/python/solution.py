# 2015 Day 3 Part 2: Perfectly Spherical Houses in a Vacuum
# Original story: https://adventofcode.com/2015/day/3
# Problem: Count houses visited by Santa and Robo-Santa alternating moves.
# Approach: Maintain two positions and one shared visited set.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
moves = Path("input.txt").read_text().strip()
dirs = {"^": (0, 1), "v": (0, -1), ">": (1, 0), "<": (-1, 0)}
pos = [(0, 0), (0, 0)]
seen = {(0, 0)}
for i, ch in enumerate(moves):
    dx, dy = dirs[ch]
    who = i % 2
    x, y = pos[who]
    pos[who] = (x + dx, y + dy)
    seen.add(pos[who])
print(len(seen))
