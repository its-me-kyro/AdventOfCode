# 2019 Day 16 Part 1: Flawed Frequency Transmission
# Original story: https://adventofcode.com/2019/day/16
# Problem: Find first eight digits after 100 phases.
# Approach: Compute repeated-pattern dot products using prefix sums and absolute last digit.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import sys
from itertools import accumulate
part=1
base=list(map(int,Path('input.txt').read_text().strip()))
a=dict(zip(sys.argv[1::2],sys.argv[2::2]));phases=int(a.get('--phases',100))
def step(s):
    n=len(s);p=list(accumulate(s,initial=0));out=[]
    for k in range(1,n+1):
        j=k-1;t=0
        while j<n:
            t+=p[min(j+k,n)]-p[j];j+=2*k
            if j<n:t-=p[min(j+k,n)]-p[j];j+=2*k
        out.append(abs(t)%10)
    return out
if part==1:s=base
else:
    n=len(base)*int(a.get('--repeat',10000));o=int(a.get('--offset',''.join(map(str,base[:7]))))
    if not 0<=o<=n-8:raise ValueError('message offset is out of range')
    if o>=n//2:
        s=bytearray(base[i%len(base)] for i in range(o,n))
        for _ in range(phases):
            t=0
            for i in range(len(s)-1,-1,-1):t=(t+s[i])%10;s[i]=t
        print(''.join(map(str,s[:8])));raise SystemExit
    s=[base[i%len(base)] for i in range(n)]
for _ in range(phases):s=step(s)
o=0 if part==1 else o
print(''.join(map(str,s[o:o+8])))
