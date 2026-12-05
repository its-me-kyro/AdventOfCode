# 2022 Day 19 Part 1: Not Enough Minerals
# Original story: https://adventofcode.com/2022/day/19
# Problem: Sum blueprint quality at 24 minutes.
# Approach: DFS resource/robot states with capped resources, optimistic geode bounds and memoization.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import argparse, math, re
p=argparse.ArgumentParser()
p.add_argument('--minutes',type=int,default=24 if 1==1 else 32)
minutes=p.parse_args().minutes

def solve(cost):
    caps=tuple(max(row[r] for row in cost) for r in range(3))
    memo={}
    def search(t,stock,robots):
        if t<=1: return t*robots[3]
        # Production in the last minute cannot buy another robot.
        stock=tuple(min(stock[j],caps[j]*t-robots[j]*(t-1)) for j in range(3))
        key=(t,stock,robots)
        if key in memo: return memo[key]
        best=robots[3]*t
        for i in (3,2,1,0):
            if i<3 and robots[i]>=caps[i]: continue
            wait=0
            for c,x,r in zip(cost[i],stock,robots):
                if c>x:
                    if not r: break
                    wait=max(wait,(c-x+r-1)//r)
            else:
                d=wait+1
                if d>=t: continue
                nxt=t-d
                rates=list(robots); rates[i]+=1
                # Ignore resource restrictions for the optimistic estimate.
                upper=robots[3]*d+rates[3]*nxt+nxt*(nxt-1)//2
                if upper<=best: continue
                materials=tuple(stock[j]+d*robots[j]-cost[i][j] for j in range(3))
                best=max(best,robots[3]*d+search(nxt,materials,tuple(rates)))
        memo[key]=best
        return best
    return search(minutes,(0,0,0),(1,0,0,0))

values=[]
for line in Path("input.txt").read_text().splitlines():
    if not line.strip(): continue
    if 1==2 and len(values)==3: break
    idx,a,b,c,d,e,f=map(int,re.findall(r'\d+',line))
    v=solve(((a,0,0),(b,0,0),(c,d,0),(e,0,f)))
    values.append(idx*v if 1==1 else v)
print(sum(values) if 1==1 else math.prod(values))
