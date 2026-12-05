# 2023 Day 20 Part 2: Pulse Propagation
# Original story: https://adventofcode.com/2023/day/20
# Problem: Find first low pulse to rx.
# Approach: Detect full network cycles or analyze independent feeder periods/phases and combine congruences, verify topology.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from collections import defaultdict, deque
from math import gcd
from pathlib import Path
import sys

PART=2
modules={}
incoming=defaultdict(list)
for line in Path("input.txt").read_text().splitlines():
    if not line.strip(): continue
    raw,right=line.split(" -> ")
    kind,name=(raw[0],raw[1:]) if raw.startswith(("%","&")) else ("b",raw)
    dest=right.split(", ")
    modules[name]=(kind,dest)
    for d in dest:
        if name not in incoming[d]: incoming[d].append(name)
flip={name:False for name,(kind,_) in modules.items() if kind=="%"}
mem={name:{src:False for src in incoming[name]} for name,(kind,_) in modules.items() if kind=="&"}

def press(track=None):
    q=deque([("button","broadcaster",False,())])
    counts=[0,0];low=False;events=defaultdict(list);n=0
    while q:
        src,dst,value,path=q.popleft();n+=1
        if n>1000000:raise ValueError("press did not quiesce within the event guard")
        counts[value]+=1;low|=dst=="rx" and not value
        if dst==track:events[src].append(((len(path),path),value))
        if dst not in modules:continue
        kind,dests=modules[dst]
        if kind=="%":
            if value:continue
            value=flip[dst]=not flip[dst]
        elif kind=="&":
            mem[dst][src]=value
            value=not all(mem[dst].values())
        for i,d in enumerate(dests):
            q.append((dst,d,value,path+(i,) if track is not None else ()))
    return counts,low,events

def state(names):
    return tuple(v for name in names for v in ((flip[name],) if name in flip else tuple(mem.get(name,{}).values())))

def decomposition():
    if len(incoming["rx"])!=1 or incoming["broadcaster"]:return None
    gate=incoming["rx"][0]
    if gate not in mem or not incoming[gate]:return None
    branches={};used=set()
    for src in incoming[gate]:
        cone=set();todo=[src]
        while todo:
            n=todo.pop()
            if n==gate:return None
            if n=="broadcaster" or n in cone:continue
            cone.add(n)
            todo.extend(incoming[n])
        if cone&used:return None
        used|=cone;branches[src]=sorted(cone)
    # Each branch sees the same button stimulus and owns disjoint persistent state.
    return gate,branches

def crt(a,m,b,n):
    g=gcd(m,n)
    if (b-a)%g:return None
    k=((b-a)//g*pow(m//g,-1,n//g))%(n//g) if n//g>1 else 0
    return (a+m*k)%(m*(n//g)),m*(n//g)

def first_low():
    plan=decomposition()
    if plan is None:
        seen=set();names=sorted(modules);i=0
        while state(names) not in seen:
            seen.add(state(names));i+=1
            if press()[1]:return i
        return -1
    gate,branches=plan
    seen={s:{} for s in branches};history={s:[] for s in branches};cycles={}
    i=0
    while True:
        for s,ns in branches.items():
            key=state(ns)+(mem[gate][s],)
            if s not in cycles:
                if key in seen[s]:cycles[s]=(seen[s][key],i-seen[s][key])
                else:seen[s][key]=i
        if len(cycles)==len(branches):break
        starts=dict(mem[gate])
        _,low,events=press(gate)
        if low:return i+1
        for s in branches:history[s].append((starts[s],events[s]))
        i+=1
    lower=i+1
    best=None;allowed={}
    # FIFO rank: number of edges first, then the destination order along the path.
    for trigger,(start,period) in cycles.items():
        for j in range(start,start+period):
            for rank,val in history[trigger][j][1]:
                if not val:continue
                constraints=[]
                for s,(base,n) in cycles.items():
                    if s==trigger:continue
                    cache_key=(s,rank)
                    if cache_key not in allowed:
                        residues=[]
                        for u in range(base,base+n):
                            high,ev=history[s][u]
                            for key,pulse in ev:
                                if key>=rank:break
                                high=pulse
                            if high:residues.append((u+1)%n)
                        allowed[cache_key]=residues
                    residues=allowed[cache_key]
                    if not residues:break
                    if len(residues)<n:constraints.append((n,residues))
                else:
                    states={( (j+1)%period,period)}
                    for n,rs in sorted(constraints,key=lambda p:len(p[1])):
                        states={new for a,m in states for b in rs if (new:=crt(a,m,b,n)) is not None}
                        if not states:break
                    for a,m in states:
                        candidate=a+max(0,(lower-a+m-1)//m)*m
                        best=candidate if best is None else min(best,candidate)
    return -1 if best is None else best

if PART==1:
    args=sys.argv[1:]
    if args and (len(args)!=2 or args[0]!="--presses"):raise ValueError("use --presses N")
    total=[0,0];count=int(args[1]) if args else 1000
    if count<0:raise ValueError("negative count")
    for _ in range(count):
        c=press()[0];total[0]+=c[0];total[1]+=c[1]
    print(total[0]*total[1])
else:
    print(first_low())
