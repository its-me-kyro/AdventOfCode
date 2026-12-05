# 2021 Day 20 Part 1: Trench Map
# Original story: https://adventofcode.com/2021/day/20
# Problem: Count lit pixels after two enhancements.
# Approach: Track finite region plus infinite background bit, use 9-bit lookup and update background.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path

STEPS = 2 if 1 == 1 else 50
groups = Path('input.txt').read_text().strip().split('\n\n', 1)
rule = ''.join(groups[0].splitlines())
rows = groups[1].splitlines()
if len(rule) != 512 or set(rule) - {'.', '#'} or not rows or any(len(row) != len(rows[0]) or set(row) - {'.', '#'} for row in rows):
    raise ValueError('invalid enhancement algorithm or image')
different = {(x, y) for y, row in enumerate(rows) for x, c in enumerate(row) if c == '#'}
background = False
for _ in range(STEPS):
    next_background = rule[511 if background else 0] == '#'
    output = set()
    if different:
        xs, ys = zip(*different)
        for y in range(min(ys) - 1, max(ys) + 2):
            for x in range(min(xs) - 1, max(xs) + 2):
                index = 0
                for dy in (-1, 0, 1):
                    for dx in (-1, 0, 1):
                        index = 2 * index + (background ^ ((x + dx, y + dy) in different))
                if (rule[index] == '#') != next_background:
                    output.add((x, y))
    background, different = next_background, output
print('infinite' if background else len(different))
