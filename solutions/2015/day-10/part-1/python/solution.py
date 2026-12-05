# 2015 Day 10 Part 1: Elves Look, Elves Say
# Original story: https://adventofcode.com/2015/day/10
# Problem: Find sequence length after 40 look-and-say rounds.
# Approach: Run-length encode each maximal group as count followed by digit.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from itertools import groupby
from pathlib import Path
import sys

sequence = Path("input.txt").read_text().strip()
rounds = int(sys.argv[2]) if len(sys.argv) == 3 and sys.argv[1] == "--rounds" else 40
for _ in range(rounds):
    sequence = "".join(str(sum(1 for _ in run)) + digit for digit, run in groupby(sequence))
print(len(sequence))
