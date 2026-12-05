# 2015 Day 12 Part 2: JSAbacusFramework.io
# Original story: https://adventofcode.com/2015/day/12
# Problem: Ignore any object containing a value red.
# Approach: Return zero for such dictionaries; still traverse arrays.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

import json
from pathlib import Path

def total(node):
    if type(node) is int:
        return node
    if isinstance(node, list):
        return sum(map(total, node))
    if isinstance(node, dict):
        if True and "red" in node.values():
            return 0
        return sum(map(total, node.values()))
    return 0

print(total(json.loads(Path("input.txt").read_text())))
