# 2019 Day 15 Part 1: Oxygen System
# Original story: https://adventofcode.com/2019/day/15
# Problem: Find shortest path to oxygen system.
# Approach: Explore maze by cloning VM state or DFS with reverse moves; BFS on mapped cells.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
from collections import deque
import sys
part=1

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

moves=[(0,-1),(0,1),(-1,0),(1,0)]
todo=deque([(0,0,0,vm)]);board={(0,0):1};oxygen=None;shortest=None
while todo:
    x,y,d,machine=todo.popleft()
    for k,(dx,dy) in enumerate(moves,1):
        nxt=(x+dx,y+dy)
        if nxt in board:continue
        reply=machine.fork();e,s=reply.run(deque([k]))
        if e!='out' or s not in (0,1,2):raise ValueError('Invalid droid response')
        board[nxt]=s
        if s:
            todo.append((*nxt,d+1,reply))
            if s==2:oxygen=nxt;shortest=d+1
if oxygen is None:raise ValueError('Oxygen system not found')
if part==1:print(shortest)
else:
    seen={oxygen};todo=deque([(*oxygen,0)])
    while todo:
        x,y,d=todo.popleft()
        for dx,dy in moves:
            nxt=(x+dx,y+dy)
            if board.get(nxt,0) and nxt not in seen:seen.add(nxt);todo.append((*nxt,d+1))
    print(d)
