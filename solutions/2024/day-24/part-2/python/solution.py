# 2024 Day 24 Part 2: Crossed Wires
# Original story: https://adventofcode.com/2024/day/24
# Problem: Find four swapped output pairs in ripple-carry adder.
# Approach: Trace expected XOR/AND/OR full-adder structure, search candidate output swaps and validate arithmetic across inputs.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
import random
import re
import sys
from pathlib import Path

def read(text):
    init, gates = {}, {}
    for line in text.splitlines():
        if not line.strip():
            continue
        m = re.fullmatch(r'\s*(\w+)\s*:\s*([01])\s*', line)
        if m:
            if m[1] in init or m[1] in gates:
                raise ValueError('duplicate driver: ' + m[1])
            init[m[1]] = int(m[2])
        else:
            m = re.fullmatch(r'\s*(\w+)\s+(AND|OR|XOR)\s+(\w+)\s*->\s*(\w+)\s*', line)
            if not m:
                raise ValueError('invalid gate: ' + line)
            a,o,b,c = m.groups()
            if c in init or c in gates:
                raise ValueError('duplicate driver: ' + c)
            gates[c] = (o,a,b)
    return init, gates

def bits(names, prefix):
    d = {}
    for name in names:
        if not name.startswith(prefix):
            continue
        if not name[1:].isdigit():
            continue
        i = int(name[1:])
        if i in d:
            raise ValueError('duplicate logical bit')
        d[i] = name
    return d

def evaluate(init, gates):
    values = dict(init)
    pending = dict(gates)
    while pending:
        progressed = False
        for w,(o,a,b) in list(pending.items()):
            if a in values and b in values:
                x,y = values[a],values[b]
                values[w] = x&y if o=='AND' else x|y if o=='OR' else x^y
                del pending[w]
                progressed = True
        if not progressed:
            raise ValueError('circuit has a cycle or a missing wire')
    return values

def repair(init, gates, budget):
    names = list(gates)
    N = len(names)
    ids = {w:i for i,w in enumerate(names)}
    def numbered(d, size):
        if set(d) != set(range(size)):
            raise ValueError('non-contiguous adder bit indices')
        return [d[i] for i in range(size)]
    X,Y,Z = bits(init,'x'),bits(init,'y'),bits(gates,'z')
    n = len(X)
    if not n or N != 5*n-3:
        raise ValueError('not a canonical ripple-carry adder')
    x,y,z = numbered(X,n),numbered(Y,n),[ids[w] for w in numbered(Z,n+1)]
    lookup = {}
    for w,(o,a,b) in gates.items():
        key = (o,*sorted((a,b)))
        if key in lookup:
            raise ValueError('duplicate commutative gate')
        lookup[key] = ids[w]
    def get(o,a,b):
        return lookup.get((o,*sorted((a,b))),-1)
    p = [get('XOR',a,b) for a,b in zip(x,y)]
    g = [get('AND',a,b) for a,b in zip(x,y)]
    if min(p+g) < 0:
        raise ValueError('missing input half-adder')
    pairs,ors = [],[]
    for w,(op,a,b) in gates.items():
        if a not in ids or b not in ids or a==b:
            continue
        if op=='XOR':
            h=get('AND',a,b)
            if h>=0:pairs.append((ids[a],ids[b],ids[w],h))
        elif op=='OR':
            ors.append((ids[a],ids[b],ids[w]))
    if len(pairs)!=n-1 or len(ors)!=n-1:
        raise ValueError('unsupported adder gate structure')
    partner = [-1]*N
    trail=[]
    used=[False]*N
    swaps = 0
    best = budget+1
    answer = None
    ambiguous = False
    nodes=0
    def bind(a,b):
        nonlocal swaps
        if partner[a]!=-1:return partner[a]==b
        if partner[b]!=-1:return False
        if a==b:
            partner[a]=a;trail.append((a,a));return True
        if swaps>=budget or swaps>=best:return False
        partner[a]=b;partner[b]=a
        swaps+=1;trail.append((a,b));return True
    def rollback(mark):
        nonlocal swaps
        while len(trail)>mark:
            a,b=trail.pop()
            partner[a]=partner[b]=-1
            swaps-=a!=b
    def verify(candidate):
        fixed = {names[candidate[i]]: gates[w] for i,w in enumerate(names)}
        mask=(1<<n)-1
        tests = [(0,0),(mask,0),(0,mask),(mask,1),(mask,mask)]
        tests += [(1<<i,1<<i) for i in range(n)]
        tests += [((1<<i)-1,1) for i in range(1,n+1)]
        rng=random.Random(2424)
        tests += [(rng.randrange(mask+1),rng.randrange(mask+1)) for _ in range(20)]
        for a,b in tests:
            v=dict(init)
            for i in range(n):
                v[x[i]]=(a>>i)&1;v[y[i]]=(b>>i)&1
            try:
                result=evaluate(v,fixed)
            except ValueError:
                return False
            if sum(result[names[w]]<<i for i,w in enumerate(z))!=a+b:
                return False
        return True
    def walk(i, carry):
        nonlocal best,answer,ambiguous,nodes
        nodes+=1
        if nodes>2_000_000:
            raise ValueError('repair search limit exceeded')
        if swaps>best:
            return
        if i==n:
            mark=len(trail)
            if bind(carry,z[n]) and swaps<=best and all(w>=0 for w in partner):
                found=tuple(sorted(names[j] for j,k in enumerate(partner) if j!=k))
                if (swaps<best or (found!=answer and not ambiguous)) and verify(partner):
                    if swaps<best:
                        best,answer,ambiguous=swaps,found,False
                    elif found!=answer:
                        ambiguous=True
            rollback(mark)
            return
        if ambiguous and swaps>=best:
            return
        def cost(a,b):
            return int((partner[a] if partner[a]>=0 else a)!=b)
        here=[]
        for a,b,c,h in pairs:
            if used[c]:
                continue
            for u,v in ((a,b),(b,a)):
                here.append((cost(p[i],u)+cost(carry,v)+cost(c,z[i]),u,v,c,h))
        here.sort()
        for _,u,v,c,h in here:
            mark=len(trail)
            if bind(p[i],u) and bind(carry,v) and bind(c,z[i]):
                used[c]=True
                joins=[]
                for a,b,o in ors:
                    if not used[o]:
                        for q,r in ((a,b),(b,a)):
                            joins.append((cost(g[i],q)+cost(h,r),q,r,o))
                joins.sort()
                for _,q,r,o in joins:
                    mid=len(trail)
                    if bind(g[i],q) and bind(h,r):
                        used[o]=True
                        walk(i+1,o)
                        used[o]=False
                    rollback(mid)
                used[c]=False
            rollback(mark)
    if bind(p[0],z[0]):
        walk(1,g[0])
    if answer is None or ambiguous or best!=budget:
        raise ValueError('no unique minimal repair with the requested number of swaps')
    return ','.join(answer)

if __name__ == '__main__':
    init,gates = read(Path('input.txt').read_text())
    if PART == 1:
        val=evaluate(init,gates)
        print(sum(val[k]<<i for i,k in bits(val,'z').items()))
    else:
        args=sys.argv[1:]
        budget=4 if not args else int(args[1]) if len(args)==2 and args[0]=='--swaps' else -1
        if not 0<=budget<=4:
            raise ValueError('use --swaps 0..4')
        print(repair(init,gates,budget))
