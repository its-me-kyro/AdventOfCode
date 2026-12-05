# 2019 Day 13 Part 2: Care Package
# Original story: https://adventofcode.com/2019/day/13
# Problem: Win game automatically.
# Approach: Set memory zero to two; feed sign(ballX-paddleX) when input requested and track score.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
from collections import deque
import sys
part=2

class Machine:
    def __init__(self, memory, ip=0, base=0):
        self.m=memory; self.ip=ip; self.base=base
    def fork(self):
        return Machine(self.m.copy(),self.ip,self.base)
    def get(self,a):
        if a<0:raise ValueError('Negative memory address')
        return self.m.get(a,0)
    def run(self,queue):
        # Return on every output, input block, or halt. A block consumes no input.
        while True:
            ins=self.get(self.ip);op=ins%100
            def addr(k,write=False):
                m=ins//(10**(k+1))%10; raw=self.get(self.ip+k)
                if m==0:a=raw
                elif m==2:a=raw+self.base
                elif m==1 and not write:a=self.ip+k
                else:raise ValueError('Invalid parameter mode')
                if a<0:raise ValueError('Negative memory address')
                return a
            def read(k):return self.get(addr(k))
            if op==99:return 'halt',None
            if op in (1,2,7,8):
                a,b=read(1),read(2)
                self.m[addr(3,True)]={1:lambda:a+b,2:lambda:a*b,7:lambda:int(a<b),8:lambda:int(a==b)}[op]()
                self.ip+=4
            elif op==3:
                if not queue:return 'input',None
                self.m[addr(1,True)]=queue.popleft();self.ip+=2
            elif op==4:
                v=read(1);self.ip+=2;return 'out',v
            elif op in (5,6):
                take=bool(read(1))==(op==5)
                self.ip=read(2) if take else self.ip+3
            elif op==9:self.base+=read(1);self.ip+=2
            else:raise ValueError(f'Invalid opcode {op}')
program=list(map(int,Path('input.txt').read_text().strip().split(',')))
vm=Machine(dict(enumerate(program)))

if part==2:vm.m[0]=2
q=deque();board={};triple=[];score=pad=ball=0
while True:
    e,v=vm.run(q)
    if e=='halt':break
    if e=='input':
        if part==1:raise ValueError('Unexpected joystick request')
        q.append((ball>pad)-(ball<pad));continue
    triple.append(v)
    if len(triple)==3:
        x,y,t=triple;triple.clear()
        if (x,y)==(-1,0):score=t;continue
        board[x,y]=t
        if t==3:pad=x
        if t==4:ball=x
if triple:raise ValueError('Incomplete arcade output triple')
print(score if part==2 else sum(v==2 for v in board.values()))
