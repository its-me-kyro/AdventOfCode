# 2018 Day 21 Part 2: Chronal Conversion
# Original story: https://adventofcode.com/2018/day/21
# Problem: Find initial r0 giving longest run before halt.
# Approach: Collect comparison values until repeat; return last unique, optimizing verified loops.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 2
text=Path("input.txt").read_text()
import re
lines=[l.split() for l in text.splitlines() if l.strip()]
ip=int(lines[0][1]); program=[(o,int(a),int(b),int(c)) for o,a,b,c in lines[1:]]
probes=[i for i,(o,a,b,c) in enumerate(program) if o=='eqrr' and (a==0) != (b==0)]
if len(probes)!=1 or ip==0:raise ValueError('expected one register-zero halt comparison')
probe=probes[0];_,a,b,flag=program[probe];watch=a or b
if probe+3!=len(program) or program[probe+1] not in (('addr',flag,ip,ip),('addr',ip,flag,ip)):
    raise ValueError('halt comparison must branch out on equality')
use_a={'addr','addi','mulr','muli','banr','bani','borr','bori','setr','gtri','gtrr','eqri','eqrr'}
use_b={'addr','mulr','banr','borr','gtir','gtrr','eqir','eqrr'}
for i,(o,a,b,c) in enumerate(program):
    if c==0 or i!=probe and (o in use_a and a==0 or o in use_b and b==0):
        raise ValueError('register zero is used outside the halt comparison')
fast={}
for i in range(len(program)-9):
    p=program[i:i+10];q=p[0][3];t=p[1][3];k=p[2][2];d=p[3][2]
    if len({q,t,d,ip})!=4 or k<=0 or (p[0][0],p[0][1])!=('seti',0):continue
    if p[1:5]!=[('addi',q,1,t),('muli',t,k,t),('gtrr',t,d,t),('addr',t,ip,ip)] and p[1:5]!=[('addi',q,1,t),('muli',t,k,t),('gtrr',t,d,t),('addr',ip,t,ip)]:continue
    if p[5]!=('addi',ip,1,ip) or p[6][0]!='seti' or p[6][1]!=i+8 or p[6][3]!=ip or p[7]!=('addi',q,1,q):continue
    if p[8][0]!='seti' or p[8][1]!=i or p[8][3]!=ip or p[9][0]!='setr' or p[9][1]!=q or p[9][3]!=d:continue
    fast[i]=(q,t,k,d)
reg=[0]*6;pc=0;states=set();values=set();last=None
while 0<=pc<len(program):
    reg[ip]=pc
    o,a,b,c=program[pc]
    if pc==probe:
        v=reg[watch]
        if PART==1:print(v);break
        state=tuple(reg)
        if state in states:print(last);break
        states.add(state)
        if v not in values:values.add(v);last=v
        reg[c]=0
    elif pc in fast and reg[fast[pc][3]]>=0:
        q,t,k,d=fast[pc];v=reg[d]//k;reg[q]=v;reg[t]=1;reg[d]=v;reg[ip]=pc+9
    else:
        x=reg[a] if o in use_a else a;y=reg[b] if o in use_b else b
        if o.startswith('add'):v=x+y
        elif o.startswith('mul'):v=x*y
        elif o.startswith('ban'):v=x&y
        elif o.startswith('bor'):v=x|y
        elif o.startswith('set'):v=x
        elif o.startswith('gt'):v=int(x>y)
        elif o.startswith('eq'):v=int(x==y)
        else:raise ValueError('bad operation')
        reg[c]=v
    pc=reg[ip]+1
else:
    if PART==2 and last is not None:print(last)
    else:raise ValueError('no reachable halt comparison')
