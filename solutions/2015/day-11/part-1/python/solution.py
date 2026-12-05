# 2015 Day 11 Part 1: Corporate Policy
# Original story: https://adventofcode.com/2015/day/11
# Problem: Find next valid password.
# Approach: Increment base-26 strings, skip i/o/l, and check straight plus two distinct nonoverlapping pairs.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path

def advance(letters):
    i = len(letters) - 1
    while i >= 0 and letters[i] == 25:
        letters[i] = 0
        i -= 1
    if i >= 0:
        letters[i] += 1
    # Skip every string sharing the leftmost forbidden prefix.
    for i, value in enumerate(letters):
        if value in (8, 11, 14):
            letters[i:] = [value + 1] + [0] * (len(letters) - i - 1)
            break

def valid(letters):
    if not any(a + 1 == b and b + 1 == c for a, b, c in zip(letters, letters[1:], letters[2:])):
        return False
    pairs = set()
    i = 0
    while i + 1 < len(letters):
        if letters[i] == letters[i + 1]:
            pairs.add(letters[i])
            i += 2
        else:
            i += 1
    return len(pairs) >= 2

letters = [ord(c) - ord("a") for c in Path("input.txt").read_text().strip()]
for _ in range(1):
    advance(letters)
    while not valid(letters):
        advance(letters)
print("".join(chr(ord("a") + c) for c in letters))
