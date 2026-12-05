# 2024 Day 17 Part 2: Chronospatial Computer
# Original story: https://adventofcode.com/2024/day/17
# Problem: Find smallest A reproducing program output.
# Approach: Analyze loop's base-eight output structure; build A from suffix matches and verify full execution.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
import re

text = Path("input.txt").read_text()
a0,b0,c0 = (int(re.search(r"Register "+name+r":\s*(\d+)",text)[1]) for name in "ABC")
program = tuple(map(int, re.search(r"Program:\s*([\d, \t]+)",text)[1].split(",")))
if len(program)%2 or any(x<0 or x>7 for x in program): raise ValueError("invalid program")

def run(a, maximum=None):
    b,c=b0,c0
    ip=0
    result=[]
    seen=set()
    while 0<=ip<len(program):
        state=(ip,a,b,c)
        if state in seen: raise ValueError("program does not halt")
        seen.add(state)
        op,operand=program[ip:ip+2]
        if op in (0,2,5,6,7):
            if operand==7: raise ValueError("reserved combo operand")
            combo=(0,1,2,3,a,b,c)[operand]
        if op==0: a=a>>combo if combo<a.bit_length() else 0
        elif op==1: b^=operand
        elif op==2: b=combo%8
        elif op==3 and a: ip=operand;continue
        elif op==4: b^=c
        elif op==5:
            result.append(combo%8)
            if maximum is not None and len(result)>maximum: return tuple(result)
        elif op==6: b=a>>combo if combo<a.bit_length() else 0
        elif op==7: c=a>>combo if combo<a.bit_length() else 0
        ip+=2
    return tuple(result)

def validate_loop():
    # Exactly one output / divide-by-eight per iteration. B/C must not carry across it.
    pairs=list(zip(program[::2],program[1::2]))
    if pairs[-1]!=(3,0) or sum(op==3 for op,_ in pairs)!=1:
        raise ValueError("suffix search requires one final jump back to zero")
    if [operand for op,operand in pairs if op==0]!=[3] or sum(op==5 for op,_ in pairs)!=1:
        raise ValueError("suffix search requires one output and one literal divide by eight per loop")
    initialized=set()
    for op,o in pairs:
        reads=set()
        if op in (0,2,5,6,7):
            if o==7: raise ValueError("reserved combo operand")
            if o in (5,6): reads.add(o)
        if op in (1,4): reads.add(5)
        if op==4: reads.add(6)
        if not reads<=initialized: raise ValueError("loop carries B or C into next iteration")
        if op in (1,2,4,6): initialized.add(5)
        if op==7: initialized.add(6)

if PART==1:
    print(",".join(map(str,run(a0))))
else:
    validate_loop()
    candidates={0}
    for k in range(len(program)-1,-1,-1):
        target=program[k:]
        candidates={8*p+d for p in candidates for d in range(8) if run(8*p+d,len(target))==target}
        if not candidates: break
    if not candidates: raise ValueError("no quine")
    answer=min(candidates)
    if run(answer)!=program: raise ValueError("quine verification failed")
    print(answer)
