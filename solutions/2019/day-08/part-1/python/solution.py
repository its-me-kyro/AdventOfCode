# 2019 Day 8 Part 1: Space Image Format
# Original story: https://adventofcode.com/2019/day/8
# Problem: Compute checksum of layer with fewest zeros.
# Approach: Split layers of 25x6, multiply ones and twos in minimum-zero layer.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

DECODE=False
GLYPHS={}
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
