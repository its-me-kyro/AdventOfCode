# 2019 Day 22 Part 2: Slam Shuffle
# Original story: https://adventofcode.com/2019/day/22
# Problem: Find card at position 2020 after many shuffles.
# Approach: Exponentiate affine transform via binary composition and invert modulo large prime.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
import argparse

def combine(f,g,n):
    return f[0]*g[0]%n,(f[0]*g[1]+f[1])%n

def power(f,k,n):
    out=(1,0)
    while k:
        if k&1: out=combine(f,out,n)
        f=combine(f,f,n)
        k//=2
    return out

def main():
    p=argparse.ArgumentParser()
    p.add_argument('--size',type=int,default=10007 if PART==1 else 119315717514047)
    p.add_argument('--rounds',type=int,default=1 if PART==1 else 101741582076661)
    p.add_argument('--query',type=int,default=2019 if PART==1 else 2020)
    a=p.parse_args(); n=a.size
    if n<2 or a.rounds<0 or not 0<=a.query<n: p.error('invalid parameters')
    f=(1,0)
    for s in Path('input.txt').read_text().splitlines():
        s=s.strip()
        if s=='deal into new stack': g=(-1,-1)
        elif s.startswith('cut '): g=(1,-int(s[4:]))
        elif s.startswith('deal with increment '): g=(int(s[20:]),0)
        elif not s: continue
        else: raise ValueError('unrecognized shuffle')
        f=combine(g,f,n)
    m,b=power(f,a.rounds,n)
    print((m*a.query+b)%n if PART==1 else ((a.query-b)*pow(m,-1,n))%n)

if __name__=='__main__': main()
