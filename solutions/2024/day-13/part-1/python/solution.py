# 2024 Day 13 Part 1: Claw Contraption
# Original story: https://adventofcode.com/2024/day/13
# Problem: Find minimum token costs for button equations with press limits.
# Approach: Solve 2x2 integer linear system; check nonnegative integer solutions and bounds, handle degenerate case.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import re
PART = 1
M = 100 if PART==1 else None
OFFSET = 0 if PART==1 else 10**13
raw=list(map(int,re.findall(r'[-+]?\d+',Path('input.txt').read_text())))
if len(raw)%6 or min(raw,default=0)<0:
    raise ValueError('Expected nonnegative machine coordinates')

def egcd(a,b):
    if not b:return a,1,0
    g,x,y=egcd(b,a%b)
    return g,y,x-a//b*y

def calc(a,b,c,d,x,y):
    det=a*d-b*c
    if det:
        n,m=x*d-y*c,a*y-b*x
        if n%det or m%det:return 0
        n//=det;m//=det
        return 3*n+m if min(n,m)>=0 and (M is None or max(n,m)<=M) else 0
    if a*y-b*x or c*y-d*x:return 0
    u,v,t=(a,c,x) if a or c else (b,d,y)
    if not (u or v):return 0
    if not u or not v:
        step=u or v
        return t//step*(3 if u else 1) if t%step==0 and (M is None or t//step<=M) else 0
    g,i,j=egcd(u,v)
    if t%g:return 0
    n,m=i*(t//g),j*(t//g)
    dn,dm=v//g,u//g
    low=-(n//dn);high=m//dm
    if M is not None:
        low=max(low,-((M-m)//dm));high=min(high,(M-n)//dn)
    if low>high:return 0
    k=low if 3*dn>=dm else high
    return 3*(n+dn*k)+(m-dm*k)

print(sum(calc(a,b,c,d,x+OFFSET,y+OFFSET) for a,b,c,d,x,y in zip(*[iter(raw)]*6)))
