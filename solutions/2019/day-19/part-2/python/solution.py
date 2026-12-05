# 2019 Day 19 Part 2: Tractor Beam
# Original story: https://adventofcode.com/2019/day/19
# Problem: Find top-left of 100x100 fitting square.
# Approach: Track monotone beam edges by row; test opposite corner and validate fit.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from collections import defaultdict
from pathlib import Path

def load_program():
    return [int(n) for n in Path("input.txt").read_text().strip().split(",")]

def run(program, inputs=()):
    mem=defaultdict(int,enumerate(program))
    inp=iter(inputs)
    ip=base=0
    output=[]
    def address(k,dest=False):
        mode=mem[ip]//(10**(k+1))%10
        v=mem[ip+k]
        if mode==0 or (mode==2):
            p=v+(base if mode==2 else 0)
        elif mode==1 and not dest:
            p=ip+k
        else:
            raise ValueError("Invalid parameter mode")
        if p<0: raise ValueError("Negative memory address")
        return p
    while ip>=0:
        op=mem[ip]%100
        if op==99: return output
        if op in (1,2,7,8):
            a,b=mem[address(1)],mem[address(2)]
            mem[address(3,True)]={1:lambda:a+b,2:lambda:a*b,7:lambda:int(a<b),8:lambda:int(a==b)}[op]()
            ip+=4
        elif op==3:
            mem[address(1,True)]=next(inp)
            ip+=2
        elif op==4:
            output.append(mem[address(1)]);ip+=2
        elif op in (5,6):
            ip=mem[address(2)] if bool(mem[address(1)])==(op==5) else ip+3
        elif op==9:
            base+=mem[address(1)];ip+=2
        else:
            raise ValueError(f"Invalid opcode {op} at {ip}")
    raise ValueError("Negative instruction pointer")

import argparse
args=argparse.ArgumentParser()
args.add_argument("--size",type=int,default=100)
args.add_argument("--scan",type=int,default=50)
options=args.parse_args()
if min(options.scan,options.size)<1:raise ValueError("Positive size required")
code=load_program()
def affected(x,y):
    out=run(code,(x,y))
    if len(out)!=1 or out[0] not in (0,1):raise ValueError("Wrong beam response")
    return out[0]
if PART==1:
    print(sum(affected(x,y) for y in range(options.scan) for x in range(options.scan)))
else:
    # The puzzle beam is a widening band with nondecreasing row endpoints.
    n=options.size
    x=0
    for y in __import__("itertools").count(n-1):
        while not affected(x,y):x+=1
        if affected(x+n-1,y-n+1):
            print(10000*x+y-n+1);break
