# 2017 Day 18 Part 2: Duet
# Original story: https://adventofcode.com/2017/day/18
# Problem: Count sends by program 1 in two communicating programs.
# Approach: Run two register machines with queues until both blocked or terminated.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
from collections import defaultdict,deque
code=[line.split() for line in Path('input.txt').read_text().splitlines() if line.strip()]
class Program:
    def __init__(self,id):
        self.r=defaultdict(int,p=id)
        self.pc=0
        self.sent=0
        self.queue=deque()
        self.sound=None
    def value(self,x):
        return self.r[x] if x.isalpha() else int(x)
    def step(self,other=None):
        if not 0<=self.pc<len(code):return False,None
        op,x,*arg=code[self.pc]
        y=self.value(arg[0]) if arg else 0
        jump=1
        if op=='snd':
            self.sound=self.value(x)
            if other is not None:other.queue.append(self.sound);self.sent+=1
        elif op=='rcv':
            if other is not None:
                if not self.queue:return False,None
                self.r[x]=self.queue.popleft()
            elif self.value(x)!=0:return False,self.sound
        elif op=='set':self.r[x]=y
        elif op=='add':self.r[x]+=y
        elif op=='mul':self.r[x]*=y
        elif op=='mod':
            a=self.r[x]
            self.r[x]=a%abs(y) if a>=0 else -((-a)%abs(y))
        elif op=='jgz' and self.value(x)>0:jump=y
        self.pc+=jump
        return True,None
a,b=Program(0),Program(1)
if PART==1:
    while True:
        advanced,result=a.step()
        if result is not None:print(result);break
        if not advanced:raise ValueError('No sound recovered')
else:
    while True:
        active_a,_=a.step(b);active_b,_=b.step(a)
        if not (active_a or active_b):break
    print(b.sent)
