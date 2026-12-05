# 2023 Day 8 Part 2: Haunted Wasteland
# Original story: https://adventofcode.com/2023/day/8
# Problem: Find simultaneous Z-ending visits from A-ending nodes.
# Approach: Detect cycles of node/instruction states, combine valid residues via CRT; LCM only if structure permits.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART=2
text=Path("input.txt").read_text()
import re
from math import gcd
lines=text.strip().splitlines()
instructions=lines[0].strip()
if not instructions or any(x not in 'LR' for x in instructions):raise ValueError('invalid instructions')
graph={}
for line in lines[1:]:
 if not line.strip():continue
 a,b,c=re.findall(r'[A-Za-z0-9]+',line)
 graph[a]=(b,c)
def orbit(start, goal):
 seen={}; hits=set(); t=0; n=start
 while (n,t%len(instructions)) not in seen:
  seen[n,t%len(instructions)]=t
  if goal(n):hits.add(t)
  n=graph[n][instructions[t%len(instructions)]=='R'];t+=1
 mu=seen[n,t%len(instructions)]; period=t-mu
 return mu,period,hits,{h%period for h in hits if h>=mu}
if PART==1:
 print(min(orbit('AAA',lambda n:n=='ZZZ')[2],default=-1))
else:
 paths=[orbit(n,lambda x:x.endswith('Z')) for n in graph if n.endswith('A')]
 if not paths:raise ValueError('no starting nodes')
 bound=max(p[0] for p in paths)
 for t in range(bound):
  if all((t in hits if t<mu else t%per in residues) for mu,per,hits,residues in paths):
   print(t);break
 else:
  classes={0}; mod=1
  for _,p,_,residues in paths:
   g=gcd(mod,p);q=p//g; lcm=mod*q
   inverse=pow(mod//g,-1,q) if q>1 else 0
   classes={(a+mod*(((b-a)//g*inverse)%q))%lcm for a in classes for b in residues if (b-a)%g==0}
   mod=lcm
   if not classes:break
  print(min((a if a>=bound else a+((bound-a+mod-1)//mod)*mod for a in classes),default=-1))
