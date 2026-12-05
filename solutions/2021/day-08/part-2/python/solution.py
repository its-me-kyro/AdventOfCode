# 2021 Day 8 Part 2: Seven Segment Search
# Original story: https://adventofcode.com/2021/day/8
# Problem: Decode all outputs.
# Approach: Deduce patterns by set inclusion among lengths five/six and known digits, then translate.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path

def pattern(s):
    if len(set(s)) != len(s) or any(c not in 'abcdefg' for c in s):
        raise ValueError("Malformed segment token")
    return frozenset(s)

def unique(sequence):
    candidates = list(sequence)
    if len(candidates) != 1:
        raise ValueError("Ambiguous or invalid digit patterns")
    return candidates[0]

def decode(left, right):
    if len(set(left)) != 10 or len(right) != 4 or any(o not in left for o in right):
        raise ValueError("Expected ten distinct patterns and four known outputs")
    d = {}
    for n, size in [(1,2),(7,3),(4,4),(8,7)]:
        d[n] = unique(p for p in left if len(p) == size)
    sixes = [p for p in left if len(p) == 6]
    fives = [p for p in left if len(p) == 5]
    d[9] = unique(p for p in sixes if d[4] <= p)
    d[0] = unique(p for p in sixes if p != d[9] and d[1] <= p)
    d[6] = unique(p for p in sixes if p not in (d[0],d[9]))
    d[3] = unique(p for p in fives if d[1] <= p)
    d[5] = unique(p for p in fives if p != d[3] and p <= d[6])
    d[2] = unique(p for p in fives if p not in (d[3],d[5]))
    if len(set(d.values())) != 10:
        raise ValueError("Digit mapping is not one-to-one")
    digits = ['abcefg','cf','acdeg','acdfg','bcdf','abdfg','abdefg','acf','abcdefg','abcdfg']
    scrambled, canonical = {}, {c: tuple(c in s for s in digits) for c in 'abcdefg'}
    for c in 'abcdefg':
        signature = tuple(c in d[n] for n in range(10))
        scrambled[c] = unique(k for k, v in canonical.items() if v == signature)
    if len(set(scrambled.values())) != 7:
        raise ValueError("Wiring is not one-to-one")
    inverse = {p:n for n,p in d.items()}
    return sum(inverse[p]*10**(3-i) for i,p in enumerate(right))

total = 0
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    left, right = [list(map(pattern, s.split())) for s in line.split('|')]
    if PART == 1:
        total += sum(len(p) in (2,3,4,7) for p in right)
    else:
        total += decode(left, right)
print(total)
