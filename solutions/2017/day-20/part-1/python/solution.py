# 2017 Day 20 Part 1: Particle Swarm
# Original story: https://adventofcode.com/2017/day/20
# Problem: Find particle staying closest in long run.
# Approach: Compare eventual Manhattan polynomial coefficients derived from acceleration, velocity and position.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

import re
from itertools import combinations
from math import isqrt
from pathlib import Path

PART = 1
particles = [tuple(map(int, re.findall(r'-?\d+', line))) for line in Path('input.txt').read_text().splitlines() if line.strip()]

def distance_coefficients(p):
    total = [0, 0, 0]
    for x, v, a in zip(p[:3], p[3:6], p[6:]):
        coefficients = (a, a + 2*v, 2*x)
        leading = next((c for c in coefficients if c), 0)
        sign = 1 if leading >= 0 else -1
        for i, c in enumerate(coefficients):
            total[i] += sign*c
    return tuple(total)

def times(a,b,c):
    if not a:
        if not b:
            return set() if c else None
        q,r=divmod(-c,b)
        return {q} if not r and q >= 1 else set()
    d=b*b-4*a*c
    if d<0:
        return set()
    s=isqrt(d)
    if s*s!=d:
        return set()
    return {q for n in (-b+s,-b-s) for q,r in [divmod(n,2*a)] if not r and q>=1}

if PART == 1:
    print(min(range(len(particles)), key=lambda i: distance_coefficients(particles[i])))
else:
    events={}
    for (i,p),(j,q) in combinations(enumerate(particles),2):
        valid=None
        for k in range(3):
            a=p[k+6]-q[k+6]; v=p[k+3]-q[k+3]; x=p[k]-q[k]
            axis=times(a,a+2*v,2*x)
            if axis is not None:
                valid=axis if valid is None else valid & axis
                if not valid: break
        for t in ({1} if valid is None else valid):
            events.setdefault(t,[]).append((i,j))
    alive=set(range(len(particles)))
    for t in sorted(events):
        remove={i for p in events[t] if all(j in alive for j in p) for i in p}
        alive.difference_update(remove)
    print(len(alive))
