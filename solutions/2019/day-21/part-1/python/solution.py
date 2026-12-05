# 2019 Day 21 Part 1: Springdroid Adventure
# Original story: https://adventofcode.com/2019/day/21
# Problem: Program robot to jump safely over holes.
# Approach: Construct Boolean logic for landing D and hole in A/B/C; translate to SpringScript and run WALK.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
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

script = "NOT A J\nNOT B T\nOR T J\nNOT C T\nOR T J\nAND D J\n"
if PART==2:
    script += "NOT E T\nNOT T T\nOR H T\nAND T J\nRUN\n"
else:
    script += "WALK\n"
out=run(load_program(), map(ord,script))
if not out or out[-1]<=255:
    raise ValueError("No damage value: "+"".join(chr(n) for n in out if 0<=n<128))
print(out[-1])
