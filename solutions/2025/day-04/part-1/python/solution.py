# 2025 Day 4 Part 1: Printing Department
# Original story: https://adventofcode.com/2025/day/4
# Problem: Count paper rolls accessible with fewer than four adjacent rolls.
# Approach: Use grid and eight-neighbor counts at each roll.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 1
text = Path("input.txt").read_text()
grid = text.splitlines()
rolls = {(r,c) for r,row in enumerate(grid) for c,ch in enumerate(row) if ch=='@'}
directions = [(a,b) for a in (-1,0,1) for b in (-1,0,1) if a or b]
def accessible():
    return { (r,c) for r,c in rolls if sum((r+a,c+b) in rolls for a,b in directions)<4 }
removed = 0
while True:
    batch = accessible()
    removed += len(batch)
    if PART == 1 or not batch: break
    rolls -= batch
print(removed)
