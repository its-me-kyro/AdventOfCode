# 2022 Day 21 Part 2: Monkey Math
# Original story: https://adventofcode.com/2022/day/21
# Problem: Solve humn so root children are equal.
# Approach: Use symbolic linear/rational equations or invert operations along unique unknown path, verify equality.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART=2
from pathlib import Path
from functools import lru_cache
nodes={}
for row in Path("input.txt").read_text().splitlines():
    k,v=row.split(": "); tokens=v.split();nodes[k]=int(v) if len(tokens)==1 else tuple(tokens)
def div(a,b):
    if b==0 or a%b:raise ValueError("division is not exact")
    return a//b
def op(o,a,b):
    if o=="+":return a+b
    if o=="-":return a-b
    if o=="*":return a*b
    if o=="/":return div(a,b)
    raise ValueError("unknown operator")
h=None
@lru_cache(None)
def val(k):
    if k=="humn" and h is not None:return h
    n=nodes[k]
    if isinstance(n,int):return n
    a,o,b=n;return op(o,val(a),val(b))
@lru_cache(None)
def dep(k):
    if k=="humn":return True
    n=nodes[k];return not isinstance(n,int) and (dep(n[0]) or dep(n[2]))
def isolate(k,t):
    while k!="humn":
        a,o,b=nodes[k];left=dep(a)
        if left==dep(b):raise ValueError("expected exactly one dependent operand")
        c=val(b if left else a)
        if o=="+": t-=c
        elif o=="-":t=t+c if left else c-t
        elif o=="*":t=div(t,c)
        elif o=="/":
            if left and not c:raise ValueError("zero divisor")
            t=t*c if left else div(c,t)
        else:raise ValueError("unknown operator")
        k=a if left else b
    return t
if PART==1:print(val("root"))
else:
    a,_,b=nodes["root"]
    if dep(a)==dep(b):raise ValueError("expected exactly one dependent root operand")
    h=isolate(a,val(b)) if dep(a) else isolate(b,val(a))
    val.cache_clear()
    if val(a)!=val(b):raise ValueError("candidate does not satisfy root equality")
    print(h)
