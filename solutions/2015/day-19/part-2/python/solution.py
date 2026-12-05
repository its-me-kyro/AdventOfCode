# 2015 Day 19 Part 2: Medicine for Rudolph
# Original story: https://adventofcode.com/2015/day/19
# Problem: Find fewest substitutions from e to target.
# Approach: Search reverse rules using A* with an admissible length bound; exploit grammar structure only if verified.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from collections import defaultdict, deque
from pathlib import Path
import re

def atoms(text):
    tokens = re.findall(r"[A-Z][a-z]?|e", text)
    if not tokens or "".join(tokens) != text:
        raise ValueError(f"invalid token sequence: {text}")
    return tokens

lines = [s.strip() for s in Path("input.txt").read_text().splitlines() if s.strip()]
target = atoms(lines.pop())
unary, binary = defaultdict(list), defaultdict(list)
fresh = 0
for line in lines:
    left, right = line.split(" => ")
    heads, rhs = atoms(left), atoms(right)
    if len(heads) != 1:
        raise ValueError("part 2 requires one element on each rule's left side")
    head = heads[0]
    if len(rhs) == 1:
        unary[rhs[0]].append((head, 1))
        continue
    # Split a long rule with unique auxiliary symbols. Charge its single
    # rewrite on the first edge only; an auxiliary suffix never starts a token.
    cost = 1
    for tok in rhs[:-2]:
        fresh += 1
        binary[tok].append((f"#{fresh}", head, cost))
        head, cost = f"#{fresh}", 0
    binary[rhs[-2]].append((rhs[-1], head, cost))

def close(cell):
    # Relax reversed unary edges to a fixed point. Only strict cost decreases
    # are accepted, so same-symbol rules and unary cycles cannot loop.
    queue = deque(cell)
    while queue:
        child = queue.popleft()
        for parent, cost in unary.get(child, ()):
            value = cell[child] + cost
            if value < cell.get(parent, float("inf")):
                cell[parent] = value
                queue.append(parent)

n = len(target)
chart = [[{} for _ in range(n+1)] for _ in range(n)]
for i, token in enumerate(target):
    chart[i][i+1][token] = 0  # An unchanged token costs no rewrite.
    close(chart[i][i+1])
for width in range(2, n+1):
    for lo in range(n-width+1):
        hi = lo+width
        cell = chart[lo][hi]
        for split in range(lo+1, hi):
            right = chart[split][hi]
            if not right:
                continue
            for first, first_cost in chart[lo][split].items():
                for second, parent, cost in binary.get(first, ()):
                    if second in right:
                        value = first_cost + right[second] + cost
                        if parent not in cell or value < cell[parent]:
                            cell[parent] = value
        close(cell)
if "e" not in chart[0][n]:
    raise ValueError("target is unreachable from e")
print(chart[0][n]["e"])
