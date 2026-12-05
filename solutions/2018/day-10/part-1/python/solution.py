# 2018 Day 10 Part 1: The Stars Align
# Original story: https://adventofcode.com/2018/day/10
# Problem: Find readable message of moving points.
# Approach: Evaluate bounding box area across time, locate minimum and render points.
# Provenance: third-party data from Justin Le (mstksg) (BSD-3-Clause); https://github.com/mstksg/advent-of-code-ocr/tree/e6bd7d3f02a6c7497c4947107effda93d9fd051b @ e6bd7d3f02a6c7497c4947107effda93d9fd051b; license notice in source
# Version: 26.5.1

# 6x10 OCR bitmap data adapted from Justin Le's advent-of-code-ocr, BSD-3-Clause.
# Pinned source: https://github.com/mstksg/advent-of-code-ocr/blob/e6bd7d3f02a6c7497c4947107effda93d9fd051b/src/Advent/OCR/LetterMap.hs
# Upstream credits the large letter measurements to usbpc. 8-high HI glyphs added for the public sample.
# 
# Copyright Author name here (c) 2020
# 
# All rights reserved.
# 
# Redistribution and use in source and binary forms, with or without
# modification, are permitted provided that the following conditions are met:
# 
#     * Redistributions of source code must retain the above copyright
#       notice, this list of conditions and the following disclaimer.
# 
#     * Redistributions in binary form must reproduce the above
#       copyright notice, this list of conditions and the following
#       disclaimer in the documentation and/or other materials provided
#       with the distribution.
# 
#     * Neither the name of Author name here nor the names of other
#       contributors may be used to endorse or promote products derived
#       from this software without specific prior written permission.
# 
# THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
# "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
# LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
# A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
# OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
# SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
# LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
# DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
# THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
# (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
# OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
from pathlib import Path
from bisect import bisect_right
import re
import sys

PART = 1
FONT = {'A': '..##../.#..#./#....#/#....#/#....#/######/#....#/#....#/#....#/#....#', 'B': '#####./#....#/#....#/#....#/#####./#....#/#....#/#....#/#....#/#####.', 'C': '.####./#....#/#...../#...../#...../#...../#...../#...../#....#/.####.', 'E': '######/#...../#...../#...../#####./#...../#...../#...../#...../######', 'F': '######/#...../#...../#...../#####./#...../#...../#...../#...../#.....', 'G': '.####./#....#/#...../#...../#...../#..###/#....#/#....#/#...##/.###.#', 'H': '#....#/#....#/#....#/#....#/######/#....#/#....#/#....#/#....#/#....#', 'J': '...###/....#./....#./....#./....#./....#./....#./#...#./#...#./.###..', 'K': '#....#/#...#./#..#../#.#.../##..../##..../#.#.../#..#../#...#./#....#', 'L': '#...../#...../#...../#...../#...../#...../#...../#...../#...../######', 'N': '#....#/##...#/##...#/#.#..#/#.#..#/#..#.#/#..#.#/#...##/#...##/#....#', 'P': '#####./#....#/#....#/#....#/#####./#...../#...../#...../#...../#.....', 'R': '#####./#....#/#....#/#....#/#####./#..#../#...#./#...#./#....#/#....#', 'X': '#....#/#....#/.#..#./.#..#./..##../..##../.#..#./.#..#./#....#/#....#', 'Z': '######/.....#/.....#/....#./...#../..#.../.#..../#...../#...../######', 'H8': '#...#/#...#/#...#/#####/#...#/#...#/#...#/#...#', 'I8': '###/.#./.#./.#./.#./.#./.#./###'}
pattern = re.compile(r"position=<\s*(-?\d+)\s*,\s*(-?\d+)\s*>\s*velocity=<\s*(-?\d+)\s*,\s*(-?\d+)\s*>")
points=[]
for row in Path("input.txt").read_text().splitlines():
    if not row.strip(): continue
    m=pattern.fullmatch(row.strip())
    if not m: raise ValueError("invalid position/velocity record")
    points.append(tuple(map(int,m.groups())))
if not points: raise ValueError("no lights")

def upper(lines):
    """Upper envelope of integer affine functions; starts are integer times."""
    by_slope={}
    for slope,intercept in lines:
        by_slope[slope]=max(intercept,by_slope.get(slope,intercept))
    hull=[]
    starts=[]
    for m,b in sorted(by_slope.items()):
        while hull:
            pm,pb=hull[-1]
            start=-((b-pb)//(m-pm))  # ceil((pb-b)/(m-pm))
            if len(hull)==1 or start>starts[-1]: break
            hull.pop();starts.pop()
        if hull: starts.append(start)
        hull.append((m,b))
    return starts,hull

env=[
    upper((sx,x) for x,y,sx,sy in points),
    upper((-sx,-x) for x,y,sx,sy in points),
    upper((sy,y) for x,y,sx,sy in points),
    upper((-sy,-y) for x,y,sx,sy in points),
]
cuts=sorted({0}|{t for starts,_ in env for t in starts if t>0})
best=None
for i,lo in enumerate(cuts):
    (xa,xb),(ya,yb),(za,zb),(wa,wb)=[h[bisect_right(s,lo)] for s,h in env]
    ax,bx=xa+ya,xb+yb+1
    ay,by=za+wa,zb+wb+1
    candidates={lo}
    if i+1<len(cuts):
        hi=cuts[i+1]-1
        candidates.add(hi)
        a=ax*ay
        if a>0:
            v=-(ax*by+ay*bx)//(2*a)
            candidates.update((max(lo,min(hi,v)),max(lo,min(hi,v+1))))
    for t in candidates:
        key=((ax*t+bx)*(ay*t+by),t)
        if best is None or key<best: best=key
t=best[1]
if PART==2:
    print(t)
    raise SystemExit
lights={(x+t*sx,y+t*sy) for x,y,sx,sy in points}
x0=min(x for x,y in lights); x1=max(x for x,y in lights)
y0=min(y for x,y in lights); y1=max(y for x,y in lights)
if (x1-x0+1)*(y1-y0+1)>1_000_000: raise ValueError("render too large")
grid=["".join("#" if (x,y) in lights else "." for x in range(x0,x1+1)) for y in range(y0,y1+1)]
if "--raster" in sys.argv[1:]:
    print("\n".join(grid))
else:
    font={v:k[0] for k,v in FONT.items()}
    occupied=sorted({x for x,y in lights})
    groups=[]
    for x in occupied:
        if not groups or x>groups[-1][-1]+1: groups.append([])
        groups[-1].append(x)
    text=""
    for group in groups:
        a,b=group[0]-x0,group[-1]-x0+1
        glyph="/".join(row[a:b] for row in grid)
        if glyph not in font:
            raise ValueError("unknown glyph; use --raster to inspect the exact display")
        text+=font[glyph]
    print(text)
