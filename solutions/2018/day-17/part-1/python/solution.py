# 2018 Day 17 Part 1: Reservoir Research
# Original story: https://adventofcode.com/2018/day/17
# Problem: Count water reached within clay y-range.
# Approach: Flow downward until blocked, spread sideways; fill rows only if bounded, recurse on spills.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 1

from pathlib import Path
import re

clay = set()
for line in Path("input.txt").read_text().splitlines():
    if not line.strip():
        continue
    axis, fixed, start, end = re.fullmatch(r"([xy])=(\d+), [xy]=(\d+)\.\.(\d+)", line.strip()).groups()
    fixed, start, end = int(fixed), int(start), int(end)
    clay.update((fixed,i) if axis=="x" else (i,fixed) for i in range(start,end+1))
lo, hi = min(y for _,y in clay), max(y for _,y in clay)
flowing, settled = set(), set()
# Explicit depth-first stack. A child returns whether it supports water above.
stack = [[500,0,0,0,False,0]]
support = False
while stack:
    f = stack[-1]
    x,y,stage,left,left_wall,right = f
    if stage == 0:
        if (x,y) in clay or (x,y) in settled:
            stack.pop(); support = True
        elif y > hi or (x,y) in flowing:
            stack.pop(); support = False
        else:
            flowing.add((x,y)); f[2]=1
            stack.append([x,y+1,0,0,False,0])
    elif stage == 1:
        if not support:
            stack.pop()
        else:
            f[2]=2; f[3]=f[5]=x
    elif stage == 2:
        if (left-1,y) in clay:
            f[4]=True; f[2]=4
        else:
            f[3]-=1; f[2]=3
            flowing.add((left-1,y))
            stack.append([left-1,y+1,0,0,False,0])
    elif stage == 3:
        f[2]=2 if support else 4
    elif stage == 4:
        if (right+1,y) in clay:
            if left_wall:
                settled.update((n,y) for n in range(left,right+1))
            stack.pop(); support = left_wall
        else:
            f[5]+=1; f[2]=5
            flowing.add((right+1,y))
            stack.append([right+1,y+1,0,0,False,0])
    elif support:
        f[2]=4
    else:
        stack.pop()
print(sum(lo<=y<=hi for _,y in (flowing if PART==1 else settled)))
