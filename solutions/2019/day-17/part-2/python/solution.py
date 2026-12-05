# 2019 Day 17 Part 2: Set and Forget
# Original story: https://adventofcode.com/2019/day/17
# Problem: Collect dust after movement program.
# Approach: Trace route, backtrack compression into main and A/B/C routines with length limits, feed VM.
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

from functools import lru_cache

code=load_program()
grid="".join(map(chr,run(code))).splitlines()
dirs=((0,-1),(1,0),(0,1),(-1,0))
scaff={(x,y) for y,r in enumerate(grid) for x,c in enumerate(r) if c in "#^>v<"}
def move(p,d):
    return p[0]+dirs[d][0],p[1]+dirs[d][1]
if PART==1:
    print(sum(x*y for x,y in scaff if all(move((x,y),d) in scaff for d in range(4))))
else:
    (p,d),=(( (x,y),"^>v<".index(c)) for y,r in enumerate(grid) for x,c in enumerate(r) if c in "^>v<")
    def compress(route):
        @lru_cache(None)
        def rec(i, functions, used):
            if i==len(route):return (),functions
            if used>=10:return None
            for k,pattern in enumerate(functions):
                if route[i:i+len(pattern)]==pattern:
                    found=rec(i+len(pattern),functions,used+1)
                    if found:return ("ABC"[k],)+found[0],found[1]
            if len(functions)<3:
                for j in range(i+1,len(route)+1):
                    part=route[i:j]
                    if len(",".join(part))>20:break
                    found=rec(j,functions+(part,),used+1)
                    if found:return ("ABC"[len(functions)],)+found[0],found[1]
            return None
        return rec(0,(),0)
    def search(p,d,seen,route):
        if seen==scaff and route:
            result=compress(route)
            if result:return result
        if len(route)==50:return None
        for turn,offset in (("L",3),("R",1)):
            dn=(d+offset)%4
            q=p;path=set();choices=[]
            n=0
            while move(q,dn) in scaff:
                q=move(q,dn);n+=1;path.add(q)
                if any(move(q,(dn+k)%4) in scaff for k in (1,3)) or len(seen|path)==len(scaff):
                    choices.append((q,n,path.copy()))
            for a,b,c in reversed(choices):
                found=search(a,dn,seen|c,route+(f"{turn},{b}",))
                if found:return found
        return None
    result=search(p,d,{p},())
    if not result:raise ValueError("No compressible scaffold traversal")
    main,func=result
    f=[",".join(t) for t in func]
    while len(f)<3:f.append(f[0])
    instructions="\n".join([",".join(main),*f,"n",""])
    code[0]=2
    output=run(code,map(ord,instructions))
    if not output or output[-1]<=255:raise ValueError("Vacuum robot did not report dust")
    print(output[-1])
