# 2016 Day 8 Part 2: Two-Factor Authentication
# Original story: https://adventofcode.com/2016/day/8
# Problem: Read displayed letters.
# Approach: Render final pixel grid and decode the glyphs.
# Provenance: third-party data from Benjamin Soyka (MIT); https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a @ a64eb666f9ebdb2235533d96e65f77b07406775a; license notice in source
# Version: 26.5.1

# Glyph data only: Benjamin Soyka, advent-of-code-ocr
# https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a
# MIT License
#
# Copyright (c) 2020, 2025 Benjamin Soyka
#
# Permission is hereby granted, free of charge, to any person obtaining a copy of
# this software and associated documentation files (the "Software"), to deal in
# the Software without restriction, including without limitation the rights to
# use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
# the Software, and to permit persons to whom the Software is furnished to do so,
# subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
# FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
# COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
# IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
# CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
GLYPHS = {'.##.\n#..#\n#..#\n####\n#..#\n#..#': 'A', '###.\n#..#\n###.\n#..#\n#..#\n###.': 'B', '.##.\n#..#\n#...\n#...\n#..#\n.##.': 'C', '####\n#...\n###.\n#...\n#...\n####': 'E', '####\n#...\n###.\n#...\n#...\n#...': 'F', '.##.\n#..#\n#...\n#.##\n#..#\n.###': 'G', '#..#\n#..#\n####\n#..#\n#..#\n#..#': 'H', '.###\n..#.\n..#.\n..#.\n..#.\n.###': 'I', '..##\n...#\n...#\n...#\n#..#\n.##.': 'J', '#..#\n#.#.\n##..\n#.#.\n#.#.\n#..#': 'K', '#...\n#...\n#...\n#...\n#...\n####': 'L', '.##.\n#..#\n#..#\n#..#\n#..#\n.##.': 'O', '###.\n#..#\n#..#\n###.\n#...\n#...': 'P', '###.\n#..#\n#..#\n###.\n#.#.\n#..#': 'R', '.###\n#...\n#...\n.##.\n...#\n###.': 'S', '#..#\n#..#\n#..#\n#..#\n#..#\n.##.': 'U', '#...\n#...\n.#.#\n..#.\n..#.\n..#.': 'Y', '####\n...#\n..#.\n.#..\n#...\n####': 'Z'}

from argparse import ArgumentParser
from pathlib import Path
import re
part = 2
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
