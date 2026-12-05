# 2017 Day 25 Part 1: The Halting Problem
# Original story: https://adventofcode.com/2017/day/25
# Problem: Compute diagnostic checksum of Turing machine.
# Approach: Parse transition table; simulate sparse tape and count ones after specified steps.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

import re
from pathlib import Path

text=Path('input.txt').read_text()
state=re.search(r'Begin in state (\w+)',text)[1]
steps=int(re.search(r'checksum after (\d+) steps?',text)[1])
sections=re.split(r'In state (\w+):',text)[1:]
transitions={}
for source,block in zip(sections[::2],sections[1::2]):
    for value,write,direction,nxt in re.findall(
        r'current value is ([01])[^\w]+Write the value ([01])[^\w]+Move one slot to the (left|right)[^\w]+Continue with state (\w+)',block
    ):
        transitions[source,int(value)]=int(write),1 if direction=='right' else -1,nxt

ones=set()
pos=0
for _ in range(steps):
    write,move,state=transitions[state,int(pos in ones)]
    if write:ones.add(pos)
    else:ones.discard(pos)
    pos+=move
print(len(ones))
