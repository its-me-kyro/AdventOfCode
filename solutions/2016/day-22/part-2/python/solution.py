# 2016 Day 22 Part 2: Grid Computing
# Original story: https://adventofcode.com/2016/day/22
# Problem: Move goal data to origin.
# Approach: Search empty-node/goal positions when capacity invariants justify reduction; otherwise track full storage states.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from collections import deque
from itertools import permutations
from pathlib import Path
import re

nodes = [tuple(map(int, m)) for m in re.findall(
    r"node-x(\d+)-y(\d+)\s+(\d+)T\s+(\d+)T\s+(\d+)T", Path("input.txt").read_text())]
capacity = [n[2] for n in nodes]
used = tuple(n[3] for n in nodes)
avail = [n[4] for n in nodes]

def viable():
    return sum(0 < used[i] <= avail[j] for i, j in permutations(range(len(nodes)), 2))

def minimum_moves():
    pos = {(x,y):i for i,(x,y,*_) in enumerate(nodes)}
    n = len(nodes)
    origin = pos[0,0]
    goal = pos[max(x for x,y in pos if y==0),0]
    nbr = [[pos[a,b] for a,b in ((x-1,y),(x+1,y),(x,y-1),(x,y+1)) if (a,b) in pos]
           for x,y,*_ in nodes]
    if goal == origin:
        return 0
    zeros = [i for i,u in enumerate(used) if u==0]
    if len(zeros)==1:
        hole = zeros[0]
        movable = [u<=capacity[hole] for u in used]
        loads = sorted(u for i,u in enumerate(used) if movable[i] and u>0)
        spaces = [capacity[i] for i in range(n) if movable[i]]
        # All mobile payloads fit any mobile node, but no two can fit together.
        # Also forbid any move across the wall boundary, or between wall nodes.
        safe = (movable[origin] and movable[goal] and loads and loads[-1]<=min(spaces)
                and (len(loads)<2 or loads[0]+loads[1]>max(spaces)))
        if safe:
            for i in range(n):
                if movable[i]:
                    continue
                for j in nbr[i]:
                    if movable[j]:
                        if used[i]<=capacity[j] or loads[0]<=avail[i]:
                            safe=False
                    elif used[i]<=avail[j]:
                        safe=False
        if safe:
            start = hole*n+goal
            seen = bytearray(n*n)
            seen[start]=1
            q = deque([(start,0)])
            while q:
                state,dist = q.popleft()
                h,g = divmod(state,n)
                if g==origin:
                    return dist
                for j in nbr[h]:
                    step = j*n+(h if j==g else g)
                    if movable[j] and not seen[step]:
                        seen[step]=1
                        q.append((step,dist+1))
            return -1
    # General search also permits merges into nonempty nodes.
    q = deque([(used,goal,0)])
    seen = {(used,goal)}
    while q:
        amounts,g,dist=q.popleft()
        if g==origin:
            return dist
        for i,u in enumerate(amounts):
            if not u:
                continue
            for j in nbr[i]:
                if u>capacity[j]-amounts[j]:
                    continue
                updated=list(amounts)
                updated[i]=0
                updated[j]+=u
                state=(tuple(updated),j if g==i else g)
                if state not in seen:
                    seen.add(state)
                    q.append((*state,dist+1))
    return -1

print(minimum_moves())
