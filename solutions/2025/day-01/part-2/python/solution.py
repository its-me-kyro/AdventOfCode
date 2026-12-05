# 2025 Day 1 Part 2: Secret Entrance
# Original story: https://adventofcode.com/2025/day/1
# Problem: Count every zero crossing including intermediate clicks.
# Approach: For right moves count multiples of 100 in (position,position+distance]; for left count multiples in [position-distance,position), then update modulo.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 2
text = Path("input.txt").read_text().strip()
pos=50;ans=0
for l in text.splitlines():
    n=int(l[1:]);d=n if l[0]=='R' else -n
    if PART==2:ans+=(pos+d)//100-pos//100 if d>=0 else (pos-1)//100-(pos+d-1)//100
    pos=(pos+d)%100
    if PART==1:ans+=pos==0
print(ans)
