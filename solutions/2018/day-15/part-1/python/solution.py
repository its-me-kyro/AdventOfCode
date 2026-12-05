# 2018 Day 15 Part 1: Beverage Bandits
# Original story: https://adventofcode.com/2018/day/15
# Problem: Compute battle outcome.
# Approach: Simulate rounds in reading order; BFS move by distance and reading-order ties; attack lowest HP with ties.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1

from pathlib import Path
from collections import deque

grid = Path("input.txt").read_text().splitlines()
floor = {(y, x) for y, row in enumerate(grid) for x, value in enumerate(row) if value in ".EG"}
initial = [(y, x, c) for y, row in enumerate(grid) for x, c in enumerate(row) if c in "EG"]

def adjacent(p):
    y, x = p
    return ((y-1,x), (y,x-1), (y,x+1), (y+1,x))

def battle(power, protect):
    units = [[(y,x), team, 200] for y,x,team in initial]
    occupied = {u[0]: i for i,u in enumerate(units)}
    left = {team: sum(u[1] == team for u in units) for team in "EG"}

    def distances(start):
        dist = {start: 0}
        queue = deque([start])
        while queue:
            p = queue.popleft()
            for q in adjacent(p):
                if q in floor and q not in occupied and q not in dist:
                    dist[q] = dist[p] + 1
                    queue.append(q)
        return dist

    rounds = 0
    seen = set()
    while all(left.values()):
        snapshot = tuple((p, hp) for p, _, hp in units)
        if snapshot in seen:
            return None
        seen.add(snapshot)
        for i in sorted(occupied.values(), key=lambda i: units[i][0]):
            p, team, hp = units[i]
            if hp <= 0:
                continue
            enemy = "G" if team == "E" else "E"
            if not left[enemy]:
                return rounds * sum(u[2] for u in units if u[2] > 0)
            def targets():
                return [occupied[q] for q in adjacent(p) if q in occupied and units[occupied[q]][1] == enemy]
            nearby = targets()
            if not nearby:
                del occupied[p]
                dist = distances(p)
                choices = [(dist[q], q) for q in dist if q != p and any(k in occupied and units[occupied[k]][1] == enemy for k in adjacent(q))]
                if choices:
                    _, goal = min(choices)
                    back = distances(goal)
                    p = min((back[q], q) for q in adjacent(p) if q in back)[1]
                    units[i][0] = p
                occupied[p] = i
                nearby = targets()
            if nearby:
                j = min(nearby, key=lambda j: (units[j][2], units[j][0]))
                units[j][2] -= power if team == "E" else 3
                if units[j][2] <= 0:
                    del occupied[units[j][0]]
                    left[enemy] -= 1
                    if protect and enemy == "E":
                        return None
        rounds += 1
    return rounds * sum(u[2] for u in units if u[2] > 0)

if PART == 1:
    result = battle(3, False)
else:
    result = next((v for power in range(3, 201) if (v := battle(power, True)) is not None), None)
if result is None:
    raise ValueError("No terminating battle under the requested conditions")
print(result)
