# 2022 Day 11 Part 1: Monkey in the Middle
# Original story: https://adventofcode.com/2022/day/11
# Problem: Find product of top two inspection counts after 20 rounds.
# Approach: Simulate item queues, operation and divide-by-three relief, then route by divisibility.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from collections import deque
import argparse
from math import lcm
from pathlib import Path
import re

PART = 1
parser = argparse.ArgumentParser()
parser.add_argument("--rounds", type=int, default=20 if PART == 1 else 10000)
args = parser.parse_args()
if args.rounds < 0:
    raise ValueError("negative rounds")
monkeys = {}
pattern = re.compile(
    r"Monkey (\d+):\s+Starting items: *([\d, ]*)\s+"
    r"Operation: new = old ([+*]) (old|\d+)\s+"
    r"Test: divisible by (\d+)\s+If true: throw to monkey (\d+)\s+If false: throw to monkey (\d+)"
)
for block in re.split(r"\n\s*\n", Path("input.txt").read_text().strip()):
    m = pattern.fullmatch(block.strip())
    if not m:
        raise ValueError(f"invalid monkey: {block}")
    i, items, op, operand, div, yes, no = m.groups()
    if int(i) in monkeys or not int(div):
        raise ValueError("duplicate monkey or zero divisor")
    monkeys[int(i)] = (deque(int(v) for v in items.split(",") if v.strip()),
                       op, None if operand == "old" else int(operand), int(div), int(yes), int(no))
ids = sorted(monkeys)
if len(ids) < 2 or any(t not in monkeys for data in monkeys.values() for t in data[-2:]):
    raise ValueError("invalid monkey targets")
modulus = lcm(*(m[3] for m in monkeys.values()))
counts = dict.fromkeys(ids, 0)
for _ in range(args.rounds):
    for i in ids:
        items, op, value, div, yes, no = monkeys[i]
        while items:
            old = items.popleft()
            other = old if value is None else value
            worry = (old + other if op == "+" else old * other)
            worry = worry // 3 if PART == 1 else worry % modulus
            counts[i] += 1
            monkeys[yes if worry % div == 0 else no][0].append(worry)
a, b = sorted(counts.values())[-2:]
print(a*b)
