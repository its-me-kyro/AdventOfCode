# 2024 Day 9 Part 1: Disk Fragmenter
# Original story: https://adventofcode.com/2024/day/9
# Problem: Find checksum after moving individual blocks left.
# Approach: Expand disk runs, two pointers swap rightmost file block into leftmost gap.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1
from pathlib import Path
from heapq import heappop,heappush
digits=list(map(int,Path("input.txt").read_text().strip()))
files=[];gaps=[];p=0
for i,n in enumerate(digits):
    if i%2==0:files.append([p,n])
    elif n:
        if gaps and sum(gaps[-1])==p:gaps[-1][1]+=n
        else:gaps.append([p,n])
    p+=n
if PART==1:
    disk=[-1]*p
    for i,(p,n) in enumerate(files):disk[p:p+n]=[i]*n
    l,r=0,len(disk)-1
    while l<r:
        if disk[l]>=0:l+=1
        elif disk[r]<0:r-=1
        else:disk[l],disk[r]=disk[r],-1;l+=1;r-=1
    answer=sum(i*v for i,v in enumerate(disk) if v>=0)
else:
    queues=[[] for _ in range(10)]
    def publish(i):
        p,n=gaps[i]
        for k in range(1,min(n,9)+1):heappush(queues[k],(p,i))
    for i in range(len(gaps)):publish(i)
    for fid in reversed(range(len(files))):
        p,n=files[fid]
        if not n:continue
        q=queues[n]
        while q and (gaps[q[0][1]][0]!=q[0][0] or gaps[q[0][1]][1]<n):heappop(q)
        if q and q[0][0]<p:
            loc,i=heappop(q);files[fid][0]=loc
            gaps[i][0]+=n;gaps[i][1]-=n;publish(i)
    answer=sum(i*(n*p+n*(n-1)//2) for i,(p,n) in enumerate(files))
print(answer)
