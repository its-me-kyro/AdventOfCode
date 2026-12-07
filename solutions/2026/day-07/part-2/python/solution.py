# 2026 Day 7 Part 2: Lava Flows
# Original story: https://adventofcode.com/2026/day/7
# Problem: Find the coordinates of the location literally named X, even when multiple clues name the same location.
# Approach: Order X last and eliminate other variables using exact integer row operations. Read X from its pivot row.
# Provenance: Project contribution; see contribution credit
# Contribution credit: @its-me-kyro
# Version: 26.8

from collections import Counter, defaultdict
from math import gcd
from pathlib import Path
import re
import sys

TARGET = "X"
PAIR = r"([+-]?\d+),([+-]?\d+)"


def equations(text):
    for line in text.splitlines():
        line = line.strip()
        if not line:
            continue
        if m := re.fullmatch(r"([A-Z]+) is at " + PAIR, line):
            yield {m[1]: 1}, int(m[2]), int(m[3])
        elif m := re.fullmatch(r"([A-Z]+) is " + PAIR + r" from ([A-Z]+)", line):
            row = Counter()
            row[m[1]] += 1
            row[m[4]] -= 1
            yield row, int(m[2]), int(m[3])
        elif m := re.fullmatch(r"([A-Z]+) is between ([A-Z]+) and ([A-Z]+)", line):
            row = Counter()
            row[m[1]] += 2
            row[m[2]] -= 1
            row[m[3]] -= 1
            yield row, 0, 0
        else:
            raise ValueError(f"Unrecognized instruction: {line}")


def solve(text):
    raw = [({v: a for v, a in row.items() if a}, x, y)
           for row, x, y in equations(text)]
    uses = defaultdict(list)
    for i, (row, _, _) in enumerate(raw):
        for name in row:
            uses[name].append(i)
    # Only equations in the target's connected component can constrain it.
    pending, names, chosen = [TARGET], {TARGET}, set()
    for name in pending:
        for i in uses[name]:
            if i not in chosen:
                chosen.add(i)
                for other in raw[i][0]:
                    if other not in names:
                        names.add(other)
                        pending.append(other)
    order = sorted(names - {TARGET}, key=lambda v: (len(uses[v]), v)) + [TARGET]
    ids = {name: i for i, name in enumerate(order)}
    target = ids[TARGET]
    pivots = {}
    for i in sorted(chosen, key=lambda i: (len(raw[i][0]), i)):
        terms, x, y = raw[i]
        row = {ids[v]: a for v, a in terms.items()}
        while row:
            col = min(row)
            if col not in pivots:
                pivots[col] = row, x, y
                break
            base, bx, by = pivots[col]
            # Cross-multiply and divide by a common factor; no rounding.
            a, b = base[col], row[col]
            common = gcd(a, b)
            a, b = a // common, b // common
            row = {v: a * k for v, k in row.items()}
            for v, k in base.items():
                row[v] = row.get(v, 0) - b * k
                if not row[v]:
                    del row[v]
            x, y = a * x - b * bx, a * y - b * by
            common = gcd(x, y, *row.values())
            if common > 1:
                row = {v: k // common for v, k in row.items()}
                x, y = x // common, y // common
        else:
            if x or y:
                raise ValueError("Inconsistent location instructions")
    if target not in pivots:
        raise ValueError(f"No unique position for {TARGET}")
    row, x, y = pivots[target]
    d = row[target]
    if x % d or y % d:
        raise ValueError("Expected integral target coordinates")
    return f"{x // d},{y // d}"


if __name__ == "__main__":
    path = sys.argv[1] if len(sys.argv) > 1 else "input.txt"
    print(solve(Path(path).read_text(encoding="utf-8")))
