# 2019 Day 2 Part 2: 1202 Program Alarm
# Original story: https://adventofcode.com/2019/day/2
# Problem: Find noun/verb producing target output.
# Approach: Enumerate 0–99 pairs on fresh memory, return 100*noun+verb.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 2
text = Path("input.txt").read_text().strip()
import argparse
parser=argparse.ArgumentParser();parser.add_argument('--noun',type=int,default=12);parser.add_argument('--verb',type=int,default=2);parser.add_argument('--target',type=int,default=19690720);args=parser.parse_args()
a=list(map(int,text.split(',')))
def run(n,v):
    m=a[:];m[1]=n;m[2]=v;i=0
    while m[i]!=99:
        op,x,y,z=m[i:i+4]
        if op not in (1,2):raise ValueError('invalid opcode')
        m[z]=m[x]+m[y] if op==1 else m[x]*m[y];i+=4
    return m[0]
if PART==1:print(run(args.noun,args.verb))
else:
    for n in range(100):
        for v in range(100):
            try:result=run(n,v)
            except (IndexError,ValueError):continue
            if result==args.target:print(100*n+v);raise SystemExit
    raise ValueError('no solution')
