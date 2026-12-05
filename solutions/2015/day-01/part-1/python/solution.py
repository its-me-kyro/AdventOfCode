# 2015 Day 1 Part 1: Not Quite Lisp
# Original story: https://adventofcode.com/2015/day/1
# Problem: Compute Santa's final floor from parentheses.
# Approach: Sum +1 for opening and -1 for closing.
# Provenance: Preserved from uploaded React archive
# Version: 26.5.1

from pathlib import Path
data = Path("input.txt").read_text().strip()
print(data.count("(") - data.count(")"))
