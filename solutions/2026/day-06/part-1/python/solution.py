# 2026 Day 6 Part 1: Obscured Airfield
# Original story: https://adventofcode.com/2026/day/6
# Problem: Find the ID of the central light in a square grid described by wire connections.
# Approach: Find the four degree-two corners and use multi-source breadth-first search. The center is the only vertex farthest from its nearest corner.
# Provenance: Project contribution; see contribution credit
# Contribution credit: @its-me-kyro
# Version: 26.8

from collections import deque
from pathlib import Path


def solve(text):
    graph = {}
    for line in text.splitlines():
        if not line.strip():
            continue
        source, destinations = (field.strip() for field in line.split("-", 1))
        neighbors = graph.setdefault(source, set())
        for field in destinations.split(","):
            target = field.strip()
            if target:
                neighbors.add(target)
                graph.setdefault(target, set()).add(source)

    if len(graph) == 1:
        return next(iter(graph))
    corners = [node for node, links in graph.items() if len(links) == 2]
    if len(corners) != 4:
        raise ValueError("Expected four corners of a square grid")
    distance = dict.fromkeys(corners, 0)
    todo = deque(corners)
    while todo:
        node = todo.popleft()
        for neighbor in graph[node]:
            if neighbor not in distance:
                distance[neighbor] = distance[node] + 1
                todo.append(neighbor)
    if len(distance) != len(graph):
        raise ValueError("The grid is disconnected")
    deepest = max(distance.values())
    centers = [node for node, depth in distance.items() if depth == deepest]
    if len(centers) != 1:
        raise ValueError("The grid does not have a unique center")
    return centers[0]


if __name__ == "__main__":
    print(solve(Path("input.txt").read_text()))
