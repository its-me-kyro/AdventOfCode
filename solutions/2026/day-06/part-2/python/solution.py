# 2026 Day 6 Part 2: Obscured Airfield
# Original story: https://adventofcode.com/2026/day/6
# Problem: Use the known positions of lights 1, 2 and 3 to find the coordinates of light 2026.
# Approach: Use distances from two neighboring corners to assign local grid coordinates. Test the eight orientations and translate to match the known positions.
# Provenance: Project contribution; see contribution credit
# Contribution credit: @its-me-kyro
# Version: 26.9

from collections import deque
from pathlib import Path
from math import isqrt
import sys


def parse(text):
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

    return graph


def distances(graph, start):
    result = {start: 0}
    todo = deque([start])
    while todo:
        node = todo.popleft()
        for neighbor in graph[node]:
            if neighbor not in result:
                result[neighbor] = result[node] + 1
                todo.append(neighbor)
    return result


def solve(text, target="2026", anchors=(("1", 47, 30), ("2", 29, 59), ("3", 56, 35))):
    graph = parse(text)
    side = isqrt(len(graph))
    corners = [node for node, links in graph.items() if len(links) == 2]
    if side * side != len(graph) or len(corners) != 4:
        raise ValueError("Expected a square grid with four corners")
    steps = side - 1
    first = distances(graph, corners[0])
    if len(first) != len(graph):
        raise ValueError("The grid is disconnected")
    adjacent = next(node for node in corners[1:] if first[node] == steps)
    second = distances(graph, adjacent)

    def relative(node):
        x, rem = divmod(first[node] - second[node] + steps, 2)
        y = first[node] - x
        if rem or not (0 <= x <= steps and 0 <= y <= steps):
            raise ValueError("Distance pair does not fit a square grid")
        return x, y

    ref, rx, ry = anchors[0]
    ox, oy = relative(ref)
    tx, ty = relative(target)
    diffs = [(relative(node), (x, y)) for node, x, y in anchors[1:]]
    results = set()
    for swap in (False, True):
        for sx in (-1, 1):
            for sy in (-1, 1):
                def locate(x, y):
                    dx, dy = x - ox, y - oy
                    if swap:
                        dx, dy = dy, dx
                    return rx + sx * dx, ry + sy * dy

                if all(locate(*point) == real for point, real in diffs):
                    results.add(locate(tx, ty))
    if len(results) != 1:
        raise ValueError("The given anchors do not locate the target uniquely")
    x, y = results.pop()
    return f"{x},{y}"


if __name__ == "__main__":
    text = Path("input.txt").read_text()
    if len(sys.argv) == 1:
        print(solve(text))
    else:
        anchors = []
        for arg in sys.argv[2:]:
            node, x, y = arg.split(":")
            anchors.append((node, int(x), int(y)))
        print(solve(text, sys.argv[1], anchors))
