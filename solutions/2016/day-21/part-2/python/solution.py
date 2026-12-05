# 2016 Day 21 Part 2: Scrambled Letters and Hash
# Original story: https://adventofcode.com/2016/day/21
# Problem: Recover original password from scrambled result.
# Approach: Reverse instructions; invert each operation, enumerate rotations for position-based rotate.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from argparse import ArgumentParser
from pathlib import Path
import re

parser = ArgumentParser()
parser.add_argument("--target", default="fbgdceah")
start = getattr(parser.parse_args(), "--target".lstrip("-"))
if not re.fullmatch(r"[a-z]+", start) or len(start) != len(set(start)):
    raise SystemExit("Expected distinct lowercase letters.")
patterns = [
    ("swap", r"swap position (\d+) with position (\d+)"),
    ("letter", r"swap letter ([a-z]) with letter ([a-z])"),
    ("rotate", r"rotate (left|right) (\d+) steps?"),
    ("based", r"rotate based on position of letter ([a-z])"),
    ("reverse", r"reverse positions (\d+) through (\d+)"),
    ("move", r"move position (\d+) to position (\d+)"),
]
def parse(line):
    for op, pattern in patterns:
        match = re.fullmatch(pattern, line)
        if match:
            return op, match.groups()
    raise ValueError(f"Unknown operation: {line}")
def rotate(s, steps):
    steps %= len(s)
    return s[-steps:] + s[:-steps]
def apply(s, instruction, reverse=False):
    op, args = instruction
    if op == "based":
        i = s.index(args[0])
        return rotate(s, 1 + i + (i >= 4))
    if op == "rotate":
        direction, amount = args
        return rotate(s, int(amount) * (1 if (direction == "right") != reverse else -1))
    if op == "letter":
        a, b = map(s.index, args)
    else:
        a, b = map(int, args)
    if not (0 <= a < len(s) and 0 <= b < len(s)):
        raise ValueError("Position outside string.")
    t = list(s)
    if op in {"swap", "letter"}:
        t[a], t[b] = t[b], t[a]
    elif op == "reverse":
        if a > b:
            raise ValueError("Reversed interval.")
        t[a:b + 1] = reversed(t[a:b + 1])
    elif op == "move":
        if reverse:
            a, b = b, a
        t.insert(b, t.pop(a))
    return "".join(t)

ops = [parse(line.strip()) for line in Path("input.txt").read_text().splitlines() if line.strip()]
if 2 == 1:
    for op in ops:
        start = apply(start, op)
    print(start)
else:
    candidates = {start}
    for op in reversed(ops):
        if op[0] == "based":
            parents = {rotate(s, i) for s in candidates for i in range(len(s))
                       if apply(rotate(s, i), op) == s}
        else:
            parents = {apply(s, op, reverse=True) for s in candidates}
        candidates = parents
    if len(candidates) != 1:
        raise SystemExit(f"Expected one preimage, found {len(candidates)}.")
    print(candidates.pop())
