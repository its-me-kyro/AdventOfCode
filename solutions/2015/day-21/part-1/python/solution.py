# 2015 Day 21 Part 1: RPG Simulator 20XX
# Original story: https://adventofcode.com/2015/day/21
# Problem: Find cheapest equipment set defeating boss.
# Approach: Enumerate legal gear and compare turns to kill using max(1, attack-defense).
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from itertools import combinations
from pathlib import Path
from collections import namedtuple

Item = namedtuple('Item', 'cost damage armor')
weapons = [Item(c, d, 0) for c, d in [(8,4),(10,5),(25,6),(40,7),(74,8)]]
armor = [Item(c, 0, a) for a, c in enumerate([0,13,31,53,75,102])]
rings = [Item(25,1,0),Item(50,2,0),Item(100,3,0),Item(20,0,1),Item(40,0,2),Item(80,0,3)]
boss = {k: int(v) for k,v in (line.split(':') for line in Path('input.txt').read_text().splitlines() if line.strip())}

def ceil_div(n, d):
    return (n + d - 1) // d

costs = []
for weapon in weapons:
    for suit in armor:
        for ring_count in range(3):
            for picked in combinations(rings, ring_count):
                items = (weapon,suit,*picked)
                damage = max(1,sum(x.damage for x in items)-boss['Armor'])
                attack = max(1,boss['Damage']-sum(x.armor for x in items))
                wins = ceil_div(boss['Hit Points'],damage) <= ceil_div(100,attack)
                if wins == (1 == 1):
                    costs.append(sum(x.cost for x in items))
if not costs:
    raise SystemExit('No loadout meets the requested outcome')
print((min if 1 == 1 else max)(costs))
