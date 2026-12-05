# 2016 Day 24 Part 1: Air Duct Spelunking
# Original story: https://adventofcode.com/2016/day/24
# Problem: Find shortest tour visiting all numbered points from zero.
# Approach: BFS pairwise grid distances then subset DP or permutations.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from collections import deque
from pathlib import Path

grid = Path("input.txt").read_text().splitlines()
markers = {int(c):(x,y) for y,row in enumerate(grid) for x,c in enumerate(row) if c in "0123456789"}
places = [markers[k] for k in sorted(markers)]
n = len(places)
def distances(start):
    q = deque([start]); seen = {start:0}
    while q:
        x,y = q.popleft()
        for a,b in ((x-1,y),(x+1,y),(x,y-1),(x,y+1)):
            if 0<=b<len(grid) and 0<=a<len(grid[b]) and grid[b][a]!="#" and (a,b) not in seen:
                seen[a,b]=seen[x,y]+1
                q.append((a,b))
    return [seen.get(p,float("inf")) for p in places]

dist = [distances(p) for p in places]
# dp[visited][last] is the shortest walk realizing that order prefix.
inf = float("inf")
all_markers=(1<<n)-1
dp=[[inf]*n for _ in range(all_markers+1)]
dp[1][0]=0
for mask in range(1,all_markers+1):
    for i,score in enumerate(dp[mask]):
        if score==inf:
            continue
        for j in range(n):
            if not (mask>>j)&1:
                nxt=mask|(1<<j)
                dp[nxt][j]=min(dp[nxt][j],score+dist[i][j])
answer=min(cost+(dist[i][0] if False else 0) for i,cost in enumerate(dp[all_markers]))
print(-1 if answer==inf else answer)
