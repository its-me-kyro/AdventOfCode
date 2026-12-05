# 2020 Day 22 Part 2: Crab Combat
# Original story: https://adventofcode.com/2020/day/22
# Problem: Play recursive combat.
# Approach: Track per-game repeated states, recurse on eligible subdecks, score winner.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
from collections import deque
import re
A,B=[deque(map(int,b.splitlines()[1:])) for b in re.split(r'\n\s*\n',text)]
def score(deck):return sum(i*n for i,n in enumerate(reversed(deck),1))
def play(a,b,recursive):
    seen=set()
    while a and b:
        state=(tuple(a),tuple(b))
        if recursive and state in seen:return 1,a
        seen.add(state);x,y=a.popleft(),b.popleft()
        if recursive and len(a)>=x and len(b)>=y:winner,_=play(deque(list(a)[:x]),deque(list(b)[:y]),True)
        else:winner=1 if x>y else 2
        if winner==1:a.extend((x,y))
        else:b.extend((y,x))
    return (1,a) if a else (2,b)
print(score(play(A,B,True)[1]))
