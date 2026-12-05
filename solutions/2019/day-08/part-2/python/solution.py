# 2019 Day 8 Part 2: Space Image Format
# Original story: https://adventofcode.com/2019/day/8
# Problem: Decode image.
# Approach: For each pixel take first nontransparent layer value, then render.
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
DECODE=True
GLYPHS={'.##.\n#..#\n#..#\n####\n#..#\n#..#': 'A', '###.\n#..#\n###.\n#..#\n#..#\n###.': 'B', '.##.\n#..#\n#...\n#...\n#..#\n.##.': 'C', '####\n#...\n###.\n#...\n#...\n####': 'E', '####\n#...\n###.\n#...\n#...\n#...': 'F', '.##.\n#..#\n#...\n#.##\n#..#\n.###': 'G', '#..#\n#..#\n####\n#..#\n#..#\n#..#': 'H', '.###\n..#.\n..#.\n..#.\n..#.\n.###': 'I', '..##\n...#\n...#\n...#\n#..#\n.##.': 'J', '#..#\n#.#.\n##..\n#.#.\n#.#.\n#..#': 'K', '#...\n#...\n#...\n#...\n#...\n####': 'L', '.##.\n#..#\n#..#\n#..#\n#..#\n.##.': 'O', '###.\n#..#\n#..#\n###.\n#...\n#...': 'P', '###.\n#..#\n#..#\n###.\n#.#.\n#..#': 'R', '.###\n#...\n#...\n.##.\n...#\n###.': 'S', '#..#\n#..#\n#..#\n#..#\n#..#\n.##.': 'U', '#...\n#...\n.#.#\n..#.\n..#.\n..#.': 'Y', '####\n...#\n..#.\n.#..\n#...\n####': 'Z'}
from argparse import ArgumentParser
from pathlib import Path

p=ArgumentParser()
p.add_argument("--width",type=int,default=25)
p.add_argument("--height",type=int,default=6)
p.add_argument("--raster",action="store_true")
a=p.parse_args()
w,h=a.width,a.height
if w<1 or h<1: p.error("image dimensions must be positive")
raw="".join(Path("input.txt").read_text().split())
area=w*h
if not raw or len(raw)%area or any(c not in "0123456789" for c in raw): raise ValueError("invalid image layers")
layers=[raw[i:i+area] for i in range(0,len(raw),area)]
if not DECODE:
    layer=min(layers,key=lambda s:s.count("0"))
    print(layer.count("1")*layer.count("2"))
else:
    if any(c not in "012" for c in raw): raise ValueError("invalid color")
    pixels="".join(next((s[i] for s in layers if s[i]!="2"),"0") for i in range(area))
    rows=["".join("#" if c=="1" else "." for c in pixels[i:i+w]) for i in range(0,area,w)]
    def decode():
        if h!=6 or w%5: return None
        output=[]
        for i in range(0,w,5):
            if any(r[i+4]=="#" for r in rows): return None
            glyph="\n".join(r[i:i+4] for r in rows)
            if "#" not in glyph: continue
            if glyph not in GLYPHS: return None
            output.append(GLYPHS[glyph])
        return "".join(output) or None
    print((None if a.raster else decode()) or "\n".join(rows))
