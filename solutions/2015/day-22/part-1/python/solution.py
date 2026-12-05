# 2015 Day 22 Part 1: Wizard Simulator 20XX
# Original story: https://adventofcode.com/2015/day/22
# Problem: Find least mana winning a spell battle.
# Approach: Dijkstra over HP, mana, boss HP, effect timers and turn; apply effects and spell legality exactly.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

"""Cost-ordered search; queued states are immediately before a player turn."""
from heapq import heappop, heappush
from pathlib import Path
from sys import argv
boss = {k: int(v) for k,v in (line.split(':') for line in Path('input.txt').read_text().splitlines() if line.strip())}
player_hp = int(argv[1]) if len(argv)>1 else 50
player_mana = int(argv[2]) if len(argv)>2 else 500
damage = boss['Damage']
spells = [(53,4,0,-1,0),(73,2,2,-1,0),(113,0,0,0,6),(173,0,0,1,6),(229,0,0,2,5)]

def effects(state):
    hp,mana,enemy,shield,poison,recharge = state
    return (hp,mana+101*bool(recharge),enemy-3*bool(poison),
            max(0,shield-1),max(0,poison-1),max(0,recharge-1))

def solve():
    initial = (player_hp,player_mana,boss['Hit Points'],0,0,0)
    q = [(0,initial)]
    best = {initial:0}
    while q:
        paid,s = heappop(q)
        if paid != best[s]:
            continue
        if s[2]<=0:
            return paid
        if 1 == 2:
            s = (s[0]-1,*s[1:])
            if s[0]<=0:
                continue
        hp,mana,enemy,*timers = effects(s)
        if enemy<=0:
            return paid
        for cost,hit,heal,slot,length in spells:
            if mana<cost or (slot>=0 and timers[slot]):
                continue
            nxt = [hp+heal,mana-cost,enemy-hit,*timers]
            if slot>=0:
                nxt[3+slot] = length
            if nxt[2]>0:
                nxt = list(effects(nxt))
                if nxt[2]>0:
                    nxt[0] -= max(1,damage-(7 if nxt[3] else 0))
            nxt = tuple(nxt)
            price = paid+cost
            if nxt[0]>0 and price<best.get(nxt,float('inf')):
                best[nxt]=price
                heappush(q,(price,nxt))
    return -1

print(solve())
