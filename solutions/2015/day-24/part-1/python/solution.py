# 2015 Day 24 Part 1: It Hangs in the Balance
# Original story: https://adventofcode.com/2015/day/24
# Problem: Find smallest first group and then least product in a three-way equal partition.
# Approach: Enumerate target-sum subsets in increasing size/product and verify remaining groups recursively.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from functools import lru_cache
from pathlib import Path

weights = sorted(map(int, Path("input.txt").read_text().split()), reverse=True)
group_count = 3
if not weights or min(weights) <= 0 or sum(weights) % group_count:
    raise ValueError("expected positive weights with a divisible total")
n = len(weights)
target = sum(weights) // group_count
full = (1 << n) - 1
prefix = [0]
for w in weights:
    prefix.append(prefix[-1] + w)

@lru_cache(None)
def feasible(mask, groups):
    # Remaining weight is exactly groups * target by construction.
    if groups == 1:
        return True
    first_bit = mask & -mask
    first = first_bit.bit_length() - 1
    # Anchor one remaining package in the group to avoid permuting groups.
    def choose(available, need, selected):
        if need == 0:
            return feasible(mask ^ selected, groups - 1)
        while available:
            bit = available & -available
            available ^= bit
            w = weights[bit.bit_length() - 1]
            if w <= need and choose(available, need - w, selected | bit):
                return True
        return False
    return choose(mask ^ first_bit, target - weights[first], first_bit)

def optimum(size):
    best = None
    def visit(i, left, need, mask, product):
        nonlocal best
        if best is not None and product >= best:
            return
        if left == 0:
            if need == 0 and feasible(full ^ mask, group_count - 1):
                best = product
            return
        if n-i < left or need > prefix[i+left]-prefix[i] or need < prefix[n]-prefix[n-left]:
            return
        for j in range(i, n-left+1):
            if weights[j] <= need:
                visit(j+1, left-1, need-weights[j], mask | (1 << j), product*weights[j])
    visit(0, size, target, 0, 1)
    return best

for size in range(1, n//group_count + 1):
    answer = optimum(size)
    if answer is not None:
        print(answer)
        break
else:
    raise ValueError("no equal partition")
