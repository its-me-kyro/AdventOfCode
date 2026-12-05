# 2025 Day 8 Part 1: Playground
# Original story: https://adventofcode.com/2025/day/8
# Problem: Connect nearest junction-box pairs and multiply three largest circuit sizes.
# Approach: Sort all pairwise squared Euclidean distances, process first required number of pairs using union-find (including redundant pairs).
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 1
text = Path("input.txt").read_text()
import argparse
parser=argparse.ArgumentParser();parser.add_argument('--pairs',type=int,default=1000);limit=parser.parse_args().pairs
points=[tuple(map(int,line.split(','))) for line in text.splitlines() if line.strip()];n=len(points)
edges=sorted((sum((a-b)**2 for a,b in zip(points[i],points[j])),i,j) for i in range(n) for j in range(i+1,n))
parent=list(range(n));size=[1]*n;components=n
def find(x):
    while parent[x]!=x:
        parent[x]=parent[parent[x]];x=parent[x]
    return x
for k,(_,i,j) in enumerate(edges):
    if PART==1 and k>=limit:break
    a,b=find(i),find(j)
    if a==b:continue
    if size[a]<size[b]:a,b=b,a
    parent[b]=a;size[a]+=size[b];components-=1
    if PART==2 and components==1:
        print(points[i][0]*points[j][0]);break
if PART==1:
    from math import prod
    print(prod(sorted((size[i] for i in range(n) if parent[i]==i),reverse=True)[:3]))
