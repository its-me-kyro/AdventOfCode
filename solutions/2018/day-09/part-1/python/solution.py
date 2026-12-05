# 2018 Day 9 Part 1: Marble Mania
# Original story: https://adventofcode.com/2018/day/9
# Problem: Find high score in marble game.
# Approach: Use deque rotations for normal insertion and special multiple-of-23 removal.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import sys
PART = 1
text = Path("input.txt").read_text(encoding="utf-8")
import re
from array import array

match = re.search(r'(\d+) players; last marble is worth (\d+) points', text)
players, limit = map(int, match.groups())
if players < 1:
    raise ValueError('At least one player is required')
if PART == 2:
    limit *= 100

# A marble number is an array index; prev/next hold the circle links.
prev = array('I', [0]) * (limit + 1)
next_ = array('I', [0]) * (limit + 1)
scores = [0] * players
current = 0
for marble in range(1, limit + 1):
    if marble % 23:
        left = next_[current]
        right = next_[left]
        prev[marble], next_[marble] = left, right
        next_[left], prev[right] = marble, marble
        current = marble
    else:
        removed = current
        for _ in range(7):
            removed = prev[removed]
        left, right = prev[removed], next_[removed]
        next_[left], prev[right] = right, left
        scores[(marble - 1) % players] += marble + removed
        current = right
print(max(scores))
