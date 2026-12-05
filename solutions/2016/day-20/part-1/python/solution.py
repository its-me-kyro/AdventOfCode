# 2016 Day 20 Part 1: Firewall Rules
# Original story: https://adventofcode.com/2016/day/20
# Problem: Find lowest IP not covered by blocked intervals.
# Approach: Sort and merge overlapping/adjacent ranges, then find first gap.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from argparse import ArgumentParser
from pathlib import Path
import re

parser = ArgumentParser()
parser.add_argument("--max", type=int, default=4294967295)
limit = parser.parse_args().max
if not 0 <= limit <= 4294967295:
    raise SystemExit("Invalid address limit.")
ranges = []
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    match = re.fullmatch(r"\s*(\d+)\s*-\s*(\d+)\s*", line)
    if not match:
        raise SystemExit("Invalid interval.")
    lo, hi = map(int, match.groups())
    if not lo <= hi <= 4294967295:
        raise SystemExit("Reversed or out-of-domain interval.")
    if lo <= limit:
        ranges.append((lo, min(hi, limit)))
cursor = 0
missing = 0
for lo, hi in sorted(ranges):
    if cursor < lo:
        if 1 == 1:
            print(cursor)
            raise SystemExit(0)
        missing += lo - cursor
    cursor = max(cursor, hi + 1)
if 1 == 1:
    if cursor > limit:
        raise SystemExit("No allowed address.")
    print(cursor)
else:
    print(missing + limit + 1 - cursor)
