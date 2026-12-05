# 2015 Day 7 Part 1: Some Assembly Required
# Original story: https://adventofcode.com/2015/day/7
# Problem: Evaluate wire a in a circuit of bitwise gates.
# Approach: Parse dependency expressions and memoize recursive 16-bit evaluation.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from functools import lru_cache
from pathlib import Path

PART = 1
MASK = 0xffff
circuit = {}
for line in Path("input.txt").read_text().splitlines():
    if line.strip():
        expression, wire = (field.strip() for field in line.split("->"))
        circuit[wire] = expression.split()

def evaluate_a(override=None):
    visiting = set()
    @lru_cache(maxsize=None)
    def signal(token):
        if token.isdecimal():
            return int(token) & MASK
        if token == "b" and override is not None:
            return override
        if token in visiting:
            raise ValueError("Circuit dependency cycle")
        visiting.add(token)
        fields = circuit[token]
        if len(fields) == 1:
            value = signal(fields[0])
        elif len(fields) == 2 and fields[0] == "NOT":
            value = ~signal(fields[1])
        else:
            left, op, right = fields
            a, b = signal(left), signal(right)
            if op == "AND": value = a & b
            elif op == "OR": value = a | b
            elif op == "LSHIFT": value = a << b if b < 16 else 0
            elif op == "RSHIFT": value = a >> b if b < 16 else 0
            else: raise ValueError(f"Unknown gate: {op}")
        visiting.remove(token)
        return value & MASK
    return signal("a")

initial = evaluate_a()
print(initial if PART == 1 else evaluate_a(initial))
