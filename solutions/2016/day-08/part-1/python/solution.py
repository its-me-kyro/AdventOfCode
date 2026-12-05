# 2016 Day 8 Part 1: Two-Factor Authentication
# Original story: https://adventofcode.com/2016/day/8
# Problem: Find number of lit screen pixels.
# Approach: Maintain Boolean matrix and implement rect plus modular row/column rotations.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from argparse import ArgumentParser
from pathlib import Path
import re
part = 1
p=ArgumentParser()
p.add_argument("--width",type=int,default=50)
p.add_argument("--height",type=int,default=6)
p.add_argument("--raster",action="store_true",help="Always print the exact screen instead of decoding it")
a=p.parse_args()
w,h=a.width,a.height
if w<=0 or h<=0: p.error("screen dimensions must be positive")
screen=[[False]*w for _ in range(h)]
for line in Path("input.txt").read_text().splitlines():
    if not line.strip(): continue
    if m:=re.fullmatch(r"rect (\d+)x(\d+)",line.strip()):
        x,y=map(int,m.groups())
        if x>w or y>h: raise ValueError("rectangle out of range")
        for row in screen[:y]: row[:x]=[True]*x
    elif m:=re.fullmatch(r"rotate row y=(\d+) by (\d+)",line.strip()):
        y,n=map(int,m.groups())
        if y>=h: raise ValueError("row out of range")
        n%=w
        screen[y]=screen[y][-n:]+screen[y][:-n] if n else screen[y]
    elif m:=re.fullmatch(r"rotate column x=(\d+) by (\d+)",line.strip()):
        x,n=map(int,m.groups())
        if x>=w: raise ValueError("column out of range")
        col=[row[x] for row in screen]
        for y,v in enumerate(col): screen[(y+n)%h][x]=v
    else: raise ValueError(f"Invalid display command: {line}")
if part==1:
    print(sum(sum(row) for row in screen))
else:
    rows=["".join("#" if v else "." for v in row) for row in screen]
    def decode():
        if h!=6 or w%5: return None
        output=[]
        for i in range(0,w,5):
            if any(row[i+4]=="#" for row in rows): return None
            glyph="\n".join(row[i:i+4] for row in rows)
            if "#" not in glyph: continue
            if glyph not in GLYPHS: return None
            output.append(GLYPHS[glyph])
        return "".join(output) or None
    print((None if a.raster else decode()) or "\n".join(rows))
