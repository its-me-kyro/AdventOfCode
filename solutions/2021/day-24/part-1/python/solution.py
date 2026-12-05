# 2021 Day 24 Part 1: Arithmetic Logic Unit
# Original story: https://adventofcode.com/2021/day/24
# Problem: Find largest valid 14-digit model number.
# Approach: Analyze repeated MONAD blocks as push/pop constraints on digit pairs; verify by interpreter.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
from functools import lru_cache
PART=1
R='wxyz'
template = [s.split() for s in """inp w
mul x 0
add x z
mod x 26
div z DIV
add x XADD
eql x w
eql x 0
mul y 0
add y 25
mul y x
add y 1
mul z y
mul y 0
add y w
add y YADD
mul y x
add z y""".splitlines()]
blocks=[]
for line in Path('input.txt').read_text().splitlines():
    if not line.strip():continue
    op,*a=line.split()
    if op=='inp': blocks.append([])
    if not blocks or op not in ('inp','add','mul','div','mod','eql') or len(a)!=(1 if op=='inp' else 2) or a[0] not in tuple(R):
        raise ValueError('invalid ALU instruction')
    if len(a)==2 and a[1] not in tuple(R): int(a[1])
    blocks[-1].append([op,*a])
if not blocks:raise ValueError('empty ALU program')
def run(block,reg,digit):
    r=list(reg)
    for op,a,*rest in block:
        j=R.index(a)
        if op=='inp':r[j]=digit;continue
        t=rest[0];v=r[R.index(t)] if t in tuple(R) else int(t)
        if op=='add':r[j]+=v
        elif op=='mul':r[j]*=v
        elif op=='div':
            if v==0:return None
            r[j]=(abs(r[j])//abs(v))*(-1 if (r[j]<0)!=(v<0) else 1)
        elif op=='mod':
            if r[j]<0 or v<=0:return None
            r[j]%=v
        else:r[j]=int(r[j]==v)
    return tuple(r)
def matches(b):
    return len(b)==18 and all(len(a)==len(t) and all(x==y or
        y in ('DIV','XADD','YADD') and x not in tuple(R) for x,y in zip(a,t)) for a,t in zip(b,template))
def optimize():
    if not all(map(matches,blocks)):return None
    params=[tuple(int(b[j][2]) for j in (4,5,15)) for b in blocks]
    if any(not(0<=ay<=16 and ((div==1 and ax>=10) or (div==26 and ax<0))) for div,ax,ay in params):return None
    pending=[];pairs=[]
    for i,(div,ax,ay) in enumerate(params):
        if div==1:pending.append((i,ay))
        else:
            if not pending:return None
            j,v=pending.pop();pairs.append((j,i,v+ax))
    if pending:return None
    out=['']*len(blocks)
    for j,i,delta in pairs:
        lo,hi=max(1,1-delta),min(9,9-delta)
        if lo>hi:raise ValueError('no accepted model number')
        a=hi if PART==1 else lo;out[j]=str(a);out[i]=str(a+delta)
    return ''.join(out)
digits=range(9,0,-1) if PART==1 else range(1,10)
attempts=0
@lru_cache(None)
def search(i,regs):
    global attempts
    if i==len(blocks):return '' if regs[3]==0 else None
    attempts+=1
    if attempts>250000:raise ValueError('generic ALU search exceeded 250000 states')
    for k in digits:
        r=run(blocks[i],regs,k)
        if r is not None and (suffix:=search(i+1,r)) is not None:return str(k)+suffix
    return None
zero=(0,0,0,0)
best=optimize()
if best is None:best=search(0,zero)
if best is None:raise ValueError('no accepted model number')
r=zero
for b,k in zip(blocks,best):
    r=run(b,r,int(k))
    if r is None:raise ValueError('invalid candidate during verification')
if r[3]!=0:raise ValueError('candidate failed independent ALU execution')
print(best)
