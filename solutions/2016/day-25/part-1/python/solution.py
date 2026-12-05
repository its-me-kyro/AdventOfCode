# 2016 Day 25 Part 1: Clock Signal
# Original story: https://adventofcode.com/2016/day/25
# Problem: Find smallest a that outputs alternating zero and one indefinitely.
# Approach: Interpret assembunny including out; reject wrong output and detect repeated machine state with alternating phase.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
from itertools import count

SOURCE = [line.split() for line in Path("input.txt").read_text().splitlines() if line.strip()]

def run(initial, clock=False):
    code = [line[:] for line in SOURCE]
    registers = {"a": initial, "b": 0, "c": 0, "d": 0}
    pc, phase, emitted = 0, 0, 0
    seen = {}
    mutable = any(op=="tgl" for op,*_ in code)
    def value(arg):
        return registers[arg] if arg in registers else int(arg)
    while 0 <= pc < len(code):
        if clock:
            state=(pc,phase,*registers.values(),tuple(line[0] for line in code) if mutable else ())
            if state in seen:
                # Determinism proves repetition. A silent cycle is not a clock.
                return emitted > seen[state]
            seen[state]=emitted
        # Collapse live instruction windows only when aliasing is excluded and
        # the exact original counter loops always terminate.
        if pc+5 < len(code):
            a,b,c,d,e,f = code[pc:pc+6]
            if ([len(z) for z in (a,b,c,d,e,f)] == [3,2,2,3,2,3]
                and [z[0] for z in (a,b,c,d,e,f)] == ["cpy","inc","dec","jnz","dec","jnz"]
                and a[2]==c[1]==d[1] and e[1]==f[1] and d[2]=="-2" and f[2]=="-5"):
                src,tmp,acc,outer=a[1],a[2],b[1],e[1]
                targets={tmp,acc,outer}
                if len(targets)==3 and targets<=registers.keys() and src not in targets:
                    x=value(src)
                    if x>0 and registers[outer]>0:
                        registers[acc]+=x*registers[outer]
                        registers[tmp]=registers[outer]=0
                        pc+=6
                        continue
        if pc+2 < len(code):
            a,b,c=code[pc:pc+3]
            if len(a)==len(b)==2 and len(c)==3 and c==["jnz",b[1],"-2"] and a[0]=="inc" and b[0]=="dec":
                acc,tmp=a[1],b[1]
                if acc!=tmp and acc in registers and tmp in registers and registers[tmp]>0:
                    registers[acc]+=registers[tmp];registers[tmp]=0
                    pc+=3
                    continue
        op,*args=code[pc]
        if op=="cpy" and args[1] in registers:
            registers[args[1]]=value(args[0])
        elif op in ("inc","dec") and args[0] in registers:
            registers[args[0]]+=1 if op=="inc" else -1
        elif op=="jnz" and value(args[0]):
            pc+=value(args[1]);continue
        elif op=="tgl":
            target=pc+value(args[0])
            if 0<=target<len(code):
                inst=code[target]
                inst[0]=("dec" if inst[0]=="inc" else "inc") if len(inst)==2 else ("cpy" if inst[0]=="jnz" else "jnz")
        elif op=="out" and clock:
            if value(args[0])!=phase:
                return False
            phase^=1
            emitted+=1
        pc+=1
    return False if clock else registers["a"]

for initial in count(1):
    if run(initial,True):
        print(initial)
        break
