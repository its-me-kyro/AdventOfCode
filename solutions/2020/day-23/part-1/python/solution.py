# 2020 Day 23 Part 1: Crab Cups
# Original story: https://adventofcode.com/2020/day/23
# Problem: Find labels clockwise after cup one after 100 moves.
# Approach: Maintain circular successor array and splice three removed cups after destination.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
from array import array
labels=list(map(int,text))
def play(size,moves):
    nxt=array('I',[0])*(size+1)
    last=labels[0]
    for v in labels[1:]:nxt[last]=v;last=v
    for v in range(max(labels)+1,size+1):nxt[last]=v;last=v
    nxt[last]=labels[0];cur=labels[0]
    for _ in range(moves):
        a=nxt[cur];b=nxt[a];c=nxt[b];nxt[cur]=nxt[c]
        d=cur-1 or size
        while d in (a,b,c):d=d-1 or size
        nxt[c]=nxt[d];nxt[d]=a;cur=nxt[cur]
    return nxt
nxt=play(len(labels),100);i=nxt[1];out=[]
while i!=1:out.append(str(i));i=nxt[i]
print(''.join(out))
