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
