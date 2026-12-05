# 2017 Day 23 Part 2: Coprocessor Conflagration
# Original story: https://adventofcode.com/2017/day/23
# Problem: Find h with a=1.
# Approach: Analyze assembly as counting composites in arithmetic progression; verify constants from input.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from math import isqrt
from pathlib import Path

PART = 2
code=[tuple(s.split()) for s in Path('input.txt').read_text().splitlines() if s.strip()]
body='''
set f 1
set d 2
set e 2
set g d
mul g e
sub g b
jnz g 2
set f 0
sub e -1
set g e
sub g b
jnz g -8
sub d -1
set g d
sub g b
jnz g -13
jnz f 2
sub h -1
set g b
sub g c
jnz g 2
jnz 1 3
sub b STEP
jnz 1 -23
'''.strip().splitlines()
def literal(s):
    try:return int(s)
    except ValueError:return None
def optimized():
    if len(code)!=32:return None
    instr=code[30]
    if len(instr)!=3 or instr[:2]!=('sub','b'):return None
    v=literal(instr[2])
    if v is None or v>=0:return None
    target=[tuple(s.replace('STEP',instr[2]).split()) for s in body]
    return -v if code[8:]==target else None
def composite(n):
    return any(n%d==0 for d in range(2,isqrt(n)+1))
registers={'a':int(PART==2)}
def val(x):
    n=literal(x)
    return registers.get(x,0) if n is None else n
pc=mul=0
step=optimized() if PART==2 else None
while 0<=pc<len(code):
    if pc==8 and step and val('b')>=3 and val('c')>=val('b') and (val('c')-val('b'))%step==0:
        registers['h']=val('h')+sum(composite(b) for b in range(val('b'),val('c')+1,step))
        break
    op,x,y=code[pc]
    if op=='set':registers[x]=val(y)
    elif op=='sub':registers[x]=val(x)-val(y)
    elif op=='mul':registers[x]=val(x)*val(y);mul+=1
    elif op=='jnz':
        if val(x)!=0:pc+=val(y);continue
    else:raise ValueError('unknown instruction')
    pc+=1
print(mul if PART==1 else val('h'))
