# 2018 Day 19 Part 2: Go With The Flow
# Original story: https://adventofcode.com/2018/day/19
# Problem: Run with register zero initialized to one.
# Approach: Recognize divisor-summing loop, verify target initialization and sum divisors in O(sqrt n).
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2

from pathlib import Path
from math import isqrt
# register mode flags and pure arithmetic operation
import operator as op
OPS = {
    "addr": (1,1,op.add), "addi": (1,0,op.add),
    "mulr": (1,1,op.mul), "muli": (1,0,op.mul),
    "banr": (1,1,op.and_), "bani": (1,0,op.and_),
    "borr": (1,1,op.or_), "bori": (1,0,op.or_),
    "setr": (1,0,lambda a,b:a), "seti": (0,0,lambda a,b:a),
    "gtir": (0,1,op.gt), "gtri": (1,0,op.gt), "gtrr": (1,1,op.gt),
    "eqir": (0,1,op.eq), "eqri": (1,0,op.eq), "eqrr": (1,1,op.eq),
}
def apply(opcode, r, a,b,c):
    m,n,fn = OPS[opcode]
    if not(0<=c<len(r)) or m and not(0<=a<len(r)) or n and not(0<=b<len(r)):
        return False
    r[c]=int(fn(r[a] if m else a, r[b] if n else b))
    return True

lines=Path("input.txt").read_text().strip().splitlines()
bound=int(lines[0].split()[1])
prog=[]
for line in lines[1:]:
    if line.strip():
        code,a,b,c=line.split()
        prog.append((code,int(a),int(b),int(c)))

def recognize(s):
    block=prog[s:s+15]
    if len(block)!=15:return None
    i,j,w,acc=block[0][3],block[1][3],block[2][3],block[6][3]
    n=block[3][2] if block[3][1]==w else block[3][1]
    if set((i,j,w,n,acc,bound))!=set(range(6)):return None
    template=[
        ("seti",1,None,i),("seti",1,None,j),("mulr",i,j,w),("eqrr",w,n,w),
        ("addr",w,bound,bound),("addi",bound,1,bound),("addr",i,acc,acc),
        ("addi",j,1,j),("gtrr",j,n,w),("addr",bound,w,bound),("seti",s+1,None,bound),
        ("addi",i,1,i),("gtrr",i,n,w),("addr",w,bound,bound),("seti",s,None,bound)]
    def matches(got,want):
        if got[0]!=want[0] or got[3]!=want[3]:return False
        if got[1]==want[1] and (want[2] is None or got[2]==want[2]):return True
        return want[0] in ("addr","mulr","eqrr") and got[1]==want[2] and got[2]==want[1]
    if not all(matches(got,want) for got,want in zip(block,template)):
        return None
    return i,j,w,n,acc

fast={s:opt for s in range(len(prog)) if (opt:=recognize(s)) is not None}
r=[int(PART==2),0,0,0,0,0]
pc=0
while 0<=pc<len(prog):
    if pc in fast:
        i,j,w,n,acc=fast[pc]; target=r[n]
        if target>0:
            total=0
            for factor in range(1,isqrt(target)+1):
                if target%factor==0:
                    total+=factor
                    if factor*factor!=target:total+=target//factor
            r[acc]+=total;r[i]=r[j]=target+1;r[w]=1
            r[bound]=pc+14;pc+=15;continue
    r[bound]=pc
    operation,a,b,c=prog[pc]
    if not apply(operation,r,a,b,c):raise ValueError("Invalid register operand")
    pc=r[bound]+1
print(r[0])
