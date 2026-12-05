# 2025 Day 12 Part 1: Christmas Tree Farm
# Original story: https://adventofcode.com/2025/day/12
# Problem: Count regions that can pack requested quantities of polyomino presents.
# Approach: Generate rotations/reflections and legal placements, solve nonoverlap packing by backtracking; use area bounds and sufficient block packing where valid.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 1
text = Path("input.txt").read_text()
import re
shapes={};regions=[];key=None
for line in text.splitlines():
    if re.fullmatch(r'\d+:',line):key=int(line[:-1]);shapes[key]=[]
    elif re.match(r'\d+x\d+:',line):
        left,right=line.split(':');w,h=map(int,left.split('x'));regions.append((w,h,list(map(int,right.split()))))
    elif line.strip():shapes[key].append(line.strip())
def orientations(rows):
    p=[(x,y) for y,r in enumerate(rows) for x,c in enumerate(r) if c=='#'];out=set()
    for _ in range(4):
        for flip in (1,-1):
            q=[(flip*x,y) for x,y in p];a=min(x for x,y in q);b=min(y for x,y in q);out.add(tuple(sorted((x-a,y-b) for x,y in q)))
        p=[(-y,x) for x,y in p]
    return sorted(out)
orient={i:orientations(rows) for i,rows in shapes.items()};sizes={i:len(v[0]) for i,v in orient.items()}
def fits(w,h,counts):
    if sum(sizes[i]*n for i,n in enumerate(counts) if n)>w*h:return False
    if sum(counts)==0:return True
    # Sufficient packing: assign every present a separate bounding-box block.
    bw=max(max(x for x,y in o)+1 for i,n in enumerate(counts) if n for o in orient[i]);bh=max(max(y for x,y in o)+1 for i,n in enumerate(counts) if n for o in orient[i])
    if (w//bw)*(h//bh)>=sum(counts):return True
    placements={}
    for i,n in enumerate(counts):
        if not n:continue
        options=set()
        for o in orient[i]:
            for y in range(h-max(y for x,y in o)):
                for x in range(w-max(x for x,y in o)):
                    options.add(sum(1<<((y+b)*w+x+a) for a,b in o))
        placements[i]=sorted(options)
        if len(options)<n:return False
    types=sorted(placements,key=lambda i:len(placements[i]))
    def search(k,left,start,used):
        if k==len(types):return True
        i=types[k]
        if left==0:return search(k+1,counts[types[k+1]] if k+1<len(types) else 0,0,used)
        for j in range(start,len(placements[i])-left+1):
            p=placements[i][j]
            if not used&p and search(k,left-1,j+1,used|p):return True
        return False
    return search(0,counts[types[0]],0,0)
print(sum(fits(w,h,c) for w,h,c in regions))
