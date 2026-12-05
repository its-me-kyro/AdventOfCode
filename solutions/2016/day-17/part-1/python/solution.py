# 2016 Day 17 Part 1: Two Steps Forward
# Original story: https://adventofcode.com/2016/day/17
# Problem: Find shortest route through vault doors controlled by MD5 of passcode plus path.
# Approach: BFS on position and complete path; door state depends on path, not only coordinates.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from collections import deque
from hashlib import md5
from pathlib import Path

key = Path("input.txt").read_text().strip().encode()
directions = ((0,-1,b"U"),(0,1,b"D"),(-1,0,b"L"),(1,0,b"R"))
states = deque([(0,0,b"")])
longest = None
while states:
    x,y,path = states.popleft()
    if (x,y) == (3,3):
        if 1 == 1:
            print(path.decode())
            break
        longest = max(longest or 0,len(path))
        continue
    for gate,(dx,dy,move) in zip(md5(key+path).hexdigest(),directions):
        nx,ny = x+dx,y+dy
        if gate in "bcdef" and 0 <= nx < 4 and 0 <= ny < 4:
            states.append((nx,ny,path+move))
else:
    print(longest if longest is not None else "no path")
