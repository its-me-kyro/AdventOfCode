# 2018 Day 24 Part 1: Immune System Simulator 20XX
# Original story: https://adventofcode.com/2018/day/24
# Problem: Find winning army's remaining units.
# Approach: Simulate target selection by effective power and initiative; attack in initiative order.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 1
text=Path("input.txt").read_text()
import re
pat=re.compile(r'(\d+) units each with (\d+) hit points(?: \(([^)]*)\))? with an attack that does (\d+) (\w+) damage at initiative (\d+)')
base=[];side=-1
for line in text.splitlines():
    if not line.strip():continue
    if line.endswith(':'):side+=1;continue
    n,h,attrs,a,t,i=pat.fullmatch(line).groups()
    effects={}
    for part in (attrs or '').split('; '):
        if part:
            kind,names=part.split(' to ')
            for name in names.split(', '):effects[name]=0 if kind=='immune' else 2
    base.append((side,int(n),int(h),int(a),t,int(i),effects))
def fight(boost):
    units=[g[1] for g in base]; attacks=[g[3]+(boost if g[0]==0 else 0) for g in base]
    def power(i):return units[i]*attacks[i]
    def damage(i,j):return power(i)*base[j][6].get(base[i][4],1)
    def remaining():return [sum(u for g,u in zip(base,units) if g[0]==s) for s in (0,1)]
    while True:
        left=remaining()
        if not all(left):return (0,left[0]) if left[0] else (1,left[1])
        taken=set();chosen={}
        for i in sorted((i for i,u in enumerate(units) if u),key=lambda i:(-power(i),-base[i][5])):
            candidates=[j for j,u in enumerate(units) if u and base[i][0]!=base[j][0] and j not in taken and damage(i,j)]
            if candidates:
                j=max(candidates,key=lambda j:(damage(i,j),power(j),base[j][5]));taken.add(j);chosen[i]=j
        kills=0
        for i in sorted(chosen,key=lambda i:-base[i][5]):
            j=chosen[i];n=min(units[j],damage(i,j)//base[j][2]);units[j]-=n;kills+=n
        if not kills:return -1,-1
if PART==1:print(fight(0)[1])
else:
    boost=0
    while True:
        winner,left=fight(boost)
        if winner==0:print(left);break
        boost+=1
