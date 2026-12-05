# 2015 Day 12 Part 1: JSAbacusFramework.io
# Original story: https://adventofcode.com/2015/day/12
# Problem: Sum every number in JSON.
# Approach: Parse JSON and recursively sum numeric leaves.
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
        if False and "red" in node.values():
            return 0
        return sum(map(total, node.values()))
    return 0

print(total(json.loads(Path("input.txt").read_text())))
