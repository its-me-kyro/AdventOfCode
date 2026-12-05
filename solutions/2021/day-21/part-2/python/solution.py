# 2021 Day 21 Part 2: Dirac Dice
# Original story: https://adventofcode.com/2021/day/21
# Problem: Find maximum universe wins with quantum dice.
# Approach: Memoized recursion on positions/scores/turn, weight sums of three dice by multiplicity.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from functools import lru_cache
from itertools import product
from collections import Counter
from pathlib import Path

PART = 2
starts = [int(s.rsplit(':', 1)[1])-1 for s in Path('input.txt').read_text().splitlines() if s.strip()]
if len(starts) != 2 or any(not 0 <= x < 10 for x in starts):
    raise ValueError('expected two starting positions from 1 to 10')

def deterministic(p):
    scores = [0,0]
    rolls = turn = 0
    while True:
        move = sum((rolls + i) % 100 + 1 for i in range(3))
        rolls += 3
        p[turn] = (p[turn]+move)%10
        scores[turn] += p[turn]+1
        if scores[turn] >= 1000:
            return scores[1-turn]*rolls
        turn = 1-turn

frequencies = Counter(map(sum, product(range(1,4),repeat=3)))
@lru_cache(maxsize=None)
def quantum(current, other, score, other_score):
    a = b = 0
    for move,n in frequencies.items():
        p = (current+move)%10
        s = score+p+1
        if s >= 21:
            a += n
        else:
            next_other, next_current = quantum(other,p,other_score,s)
            a += n*next_current
            b += n*next_other
    return a,b

print(deterministic(starts) if PART == 1 else max(quantum(*starts,0,0)))
