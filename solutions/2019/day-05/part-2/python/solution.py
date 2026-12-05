# 2019 Day 5 Part 2: Sunny with a Chance of Asteroids
# Original story: https://adventofcode.com/2019/day/5
# Problem: Run with input five and new jump/comparison instructions.
# Approach: Implement opcodes 5–8 and report diagnostic output.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from collections import defaultdict, deque
from itertools import permutations
from pathlib import Path

class Intcode:
    def __init__(self, program, values=()):
        self.mem=defaultdict(int,enumerate(program))
        self.input=deque(values)
        self.pc=self.relative=0
        self.halted=False

    def get(self, addr):
        if addr < 0:
            raise ValueError("negative memory address")
        return self.mem.get(addr,0)

    def resume(self):
        if self.halted:
            return "halt",None
        while True:
            ins=self.get(self.pc)
            if ins<0:
                raise ValueError("negative instruction")
            op=ins%100
            def parameter(n,write=False):
                mode=(ins//(10**(n+1)))%10
                value=self.get(self.pc+n)
                if mode==1 and not write:
                    return value
                if mode not in (0,2):
                    raise ValueError("invalid parameter mode")
                address=value+(self.relative if mode==2 else 0)
                if address<0:
                    raise ValueError("negative memory address")
                return address if write else self.get(address)
            if op in (1,2,7,8):
                a,b=parameter(1),parameter(2)
                self.mem[parameter(3,True)]={1:lambda:a+b,2:lambda:a*b,7:lambda:int(a<b),8:lambda:int(a==b)}[op]()
                self.pc+=4
            elif op==3:
                address=parameter(1,True)
                if not self.input:
                    return "blocked",None
                self.mem[address]=self.input.popleft()
                self.pc+=2
            elif op==4:
                value=parameter(1)
                self.pc+=2
                return "output",value
            elif op in (5,6):
                condition,target=parameter(1),parameter(2)
                self.pc=target if bool(condition)==(op==5) else self.pc+3
            elif op==9:
                self.relative+=parameter(1)
                self.pc+=2
            elif op==99:
                self.halted=True
                return "halt",None
            else:
                raise ValueError(f"unknown opcode {op}")

def run(program,values):
    vm=Intcode(program,values)
    result=[]
    while True:
        state,value=vm.resume()
        if state=="halt":
            return result
        if state=="blocked":
            raise ValueError("program requested additional input")
        result.append(value)

program=list(map(int,Path("input.txt").read_text().strip().split(",")))

result=run(program,[5])
if not result: raise ValueError("missing diagnostic output")
print(result[-1])
