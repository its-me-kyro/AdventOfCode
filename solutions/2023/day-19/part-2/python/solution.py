# 2023 Day 19 Part 2: Aplenty
# Original story: https://adventofcode.com/2023/day/19
# Problem: Count all accepted x/m/a/s values from 1 to 4000.
# Approach: Recursively split hyperrectangles on thresholds, sum accepted volumes.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
import re, sys
from math import prod

workflows = {}
items = []
for line in Path("input.txt").read_text().splitlines():
    if not line.strip(): continue
    if line.startswith("{"):
        values = dict((c,int(n)) for c,n in re.findall(r"([xmas])=(\d+)",line))
        items.append(tuple(values[c] for c in "xmas"))
        continue
    name, rules = line.rstrip("}").split("{", 1)
    parsed = []
    for rule in rules.split(","):
        if ":" not in rule: parsed.append((-1,"",0,rule)); continue
        cond, target = rule.split(":")
        parsed.append(("xmas".index(cond[0]),cond[1],int(cond[2:]),target))
    workflows[name] = parsed

def accepted(item):
    name, visited = "in", set()
    while name not in {"A","R"}:
        if name in visited: raise ValueError("nonterminating item workflow")
        visited.add(name)
        for i,op,n,target in workflows[name]:
            if i < 0 or (item[i] < n if op == "<" else item[i] > n):
                name = target
                break
        else: raise ValueError("missing fallback")
    return name == "A"

def volume(name, bounds, active):
    if name == "R": return 0
    if name == "A": return prod(b-a+1 for a,b in bounds)
    key = (name, bounds)
    if key in active: raise ValueError("nonterminating workflow box")
    active.add(key)
    total = 0
    for i,op,n,target in workflows[name]:
        if i < 0:
            total += volume(target, bounds, active)
            break
        a,b = bounds[i]
        if op == "<": hit,rest = (a,min(b,n-1)),(max(a,n),b)
        else: hit,rest = (max(a,n+1),b),(a,min(b,n))
        if hit[0] <= hit[1]:
            total += volume(target,bounds[:i]+(hit,)+bounds[i+1:],active)
        if rest[0] > rest[1]: break
        bounds = bounds[:i]+(rest,)+bounds[i+1:]
    else: raise ValueError("missing fallback")
    active.remove(key)
    return total

if PART == 1:
    print(sum(sum(p) for p in items if accepted(p)))
else:
    limit = int(sys.argv[2]) if len(sys.argv)==3 and sys.argv[1]=="--limit" else 4000
    if not 1 <= limit <= 55000: raise ValueError("limit must be 1..55000")
    print(volume("in", ((1,limit),)*4, set()))
