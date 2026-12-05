# 2017 Day 8 Part 1: I Heard You Like Registers
# Original story: https://adventofcode.com/2017/day/8
# Problem: Find largest final register after conditional updates.
# Approach: Parse instructions, default registers to zero, execute predicates and inc/dec.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
from pathlib import Path
from collections import defaultdict
import operator
compare = {"<": operator.lt, ">": operator.gt, "<=": operator.le,
           ">=": operator.ge, "==": operator.eq, "!=": operator.ne}
registers = defaultdict(int)
peak = 0
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    target, action, amount, _, check, predicate, value = line.split()
    registers[target] += 0
    if compare[predicate](registers[check], int(value)):
        registers[target] += (1 if action == "inc" else -1) * int(amount)
        peak = max(peak, registers[target])
print(max(registers.values(), default=0) if PART == 1 else peak)
