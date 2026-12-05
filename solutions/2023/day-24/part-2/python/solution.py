# 2023 Day 24 Part 2: Never Tell Me The Odds
# Original story: https://adventofcode.com/2023/day/24
# Problem: Find rock trajectory intersecting all hailstones.
# Approach: Subtract cross-product equations for pairs to linearize six unknowns; solve exactly and verify all times.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

"""Use exact integer geometry and solve the rock with rational verification."""
from argparse import ArgumentParser
from itertools import combinations
from pathlib import Path
import re

PART = 2
args = ArgumentParser()
args.add_argument("--min", type=int, default=200000000000000)
args.add_argument("--max", type=int, default=400000000000000)
opts = args.parse_args()
if opts.min > opts.max:
    raise ValueError("test bounds are reversed")
hail = []
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    values = [int(x) for x in re.findall(r"[+-]?\d+", line)]
    if len(values) != 6:
        raise ValueError("expected a position and velocity")
    hail.append((values[:3], values[3:]))

def cross(a, b):
    return [a[1]*b[2]-a[2]*b[1], a[2]*b[0]-a[0]*b[2], a[0]*b[1]-a[1]*b[0]]

def count():
    answer = 0
    for (p, u), (q, v) in combinations(hail, 2):
        den = u[0]*v[1]-u[1]*v[0]
        if not den:
            continue
        dx, dy = q[0]-p[0], q[1]-p[1]
        a, b = dx*v[1]-dy*v[0], dx*u[1]-dy*u[0]
        if den < 0:
            den, a, b = -den, -a, -b
        if a < 0 or b < 0:
            continue
        xy = (p[i]*den+u[i]*a for i in range(2))
        answer += all(opts.min*den <= t <= opts.max*den for t in xy)
    return answer

def solve():
    if len(hail)<3:
        raise ValueError("not enough hailstones")
    p, u = hail[0]
    init = cross(p, u)
    basis = [None]*6
    rank = 0
    for q, v in hail[1:]:
        dx, dy, dz = (q[i]-p[i] for i in range(3))
        a, b, c = (v[i]-u[i] for i in range(3))
        rhs = [x-y for x,y in zip(cross(q,v),init)]
        rows = ([0,c,-b,0,-dz,dy,rhs[0]],[-c,0,a,dz,0,-dx,rhs[1]],[b,-a,0,-dy,dx,0,rhs[2]])
        for row in rows:
            for i in range(6):
                if row[i] == 0:
                    continue
                if basis[i] is None:
                    basis[i] = row
                    rank += 1
                    break
                base = basis[i]
                x, y = row[i], base[i]
                row = [0]*(i+1) + [row[j]*y-base[j]*x for j in range(i+1,7)]
            else:
                if row[-1]:
                    raise ValueError("inconsistent hailstones")
        if rank == 6:
            break
    if rank < 6:
        raise ValueError("hailstones do not determine a unique rock")
    den = 1
    nums = [0]*6
    for i in range(5,-1,-1):
        row = basis[i]
        x = row[-1]*den-sum(row[j]*nums[j] for j in range(i+1,6))
        for j in range(i+1,6):
            nums[j] *= row[i]
        nums[i] = x
        den *= row[i]
    for p,u in hail:
        dp = [p[i]*den-nums[i] for i in range(3)]
        dv = [nums[i+3]-u[i]*den for i in range(3)]
        pivot = next((i for i in range(3) if dv[i]), None)
        if pivot is None:
            ok = not any(dp)
        else:
            ok = dp[pivot]*dv[pivot]>=0 and all(dp[i]*dv[pivot]==dp[pivot]*dv[i] for i in range(3))
        if not ok:
            raise ValueError("rock does not collide with every hailstone in the future")
    value, remain = divmod(sum(nums[:3]),den)
    if remain:
        raise ValueError("non-integer rock position sum")
    return value

print(count() if PART==1 else solve())
