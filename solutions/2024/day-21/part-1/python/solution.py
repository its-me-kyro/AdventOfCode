# 2024 Day 21 Part 1: Keypad Conundrum
# Original story: https://adventofcode.com/2024/day/21
# Problem: Find complexity of codes through nested robot keypads.
# Approach: Enumerate shortest valid keypad paths avoiding gaps, recursively compute cost on next directional keypad.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
from heapq import heappop, heappush
import argparse

PART = 1
cli=argparse.ArgumentParser()
cli.add_argument('--layers',type=int,default=2 if PART == 1 else 25)
layers=cli.parse_args().layers
directions='^v<>A'
steps=((-1,0),(1,0),(0,-1),(0,1))
def table(rows, costs):
    cells=[(r,c,ch) for r,row in enumerate(rows) for c,ch in enumerate(row) if ch!=' ']
    idx={(r,c):i for i,(r,c,ch) in enumerate(cells)}
    result={}
    for start,(_,_,src) in enumerate(cells):
        # State includes previous directional button, since its effect on cost
        # depends on where the controlling arm was left.
        d={(start,4):0}; queue=[(0,start,4)]
        while queue:
            cost,i,last=heappop(queue)
            if cost!=d[i,last]:continue
            r,c,_=cells[i]
            for move,(dr,dc) in enumerate(steps):
                j=idx.get((r+dr,c+dc))
                if j is None:continue
                newer=cost+costs[directions[last],directions[move]]
                if (j,move) not in d or newer<d[j,move]:
                    d[j,move]=newer; heappush(queue,(newer,j,move))
        for target,(_,_,dst) in enumerate(cells):
            result[src,dst]=min(d[target,prev]+costs[directions[prev],'A']
                                for prev in range(5) if (target,prev) in d)
    return result
if layers<0:raise ValueError('layer count must be nonnegative')
costs={(a,b):1 for a in directions for b in directions}
for _ in range(layers):costs=table((' ^A','<v>'),costs)
costs=table(('789','456','123',' 0A'),costs)
ans=0
for code in Path('input.txt').read_text().split():
    if not code.endswith('A') or not code[:-1].isascii() or not code[:-1].isdigit():
        raise ValueError('expected digits followed by A')
    ans+=int(code[:-1])*sum(costs[a,b] for a,b in zip('A'+code,code))
print(ans)
