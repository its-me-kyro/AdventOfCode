# 2020 Day 13 Part 1: Shuttle Search
# Original story: https://adventofcode.com/2020/day/13
# Problem: Find earliest bus and wait product.
# Approach: Compute wait=(-timestamp) mod bus ID and minimize.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
from math import gcd
a,b=text.splitlines(); t=int(a); buses=[(i,int(x)) for i,x in enumerate(b.split(',')) if x!='x']
wait,bus=min(((-t)%b,b) for _,b in buses);print(wait*bus)
