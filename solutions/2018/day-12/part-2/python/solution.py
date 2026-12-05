# 2018 Day 12 Part 2: Subterranean Sustainability
# Original story: https://adventofcode.com/2018/day/12
# Problem: Evaluate 50 billion generations.
# Approach: Detect normalized shape repetition and extrapolate displacement and score.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import sys

PART = 2
lines=Path("input.txt").read_text().splitlines()
initial=lines[0].split(": ",1)[1]
plants={i for i,c in enumerate(initial) if c=="#"}
rules={line.split(" => ")[0] for line in lines[1:] if line.endswith("=> #")}
if "....." in rules:
    raise ValueError("infinite plant population")
target=int(sys.argv[2]) if len(sys.argv)==3 and sys.argv[1]=="--generations" else (20 if PART==1 else 50_000_000_000)
if target<0: raise ValueError("negative generation")
t=0
seen={}
while plants and t<target:
    left=min(plants)
    shape=tuple(sorted(x-left for x in plants))
    if shape in seen:
        old_t, old_left=seen[shape]
        cycles=(target-t)//(t-old_t)
        if cycles:
            shift=(left-old_left)*cycles
            plants={x+shift for x in plants}
            t+=cycles*(t-old_t)
            continue
    else:
        seen[shape]=t,left
    candidates={x+d for x in plants for d in range(-2,3)}
    plants={x for x in candidates if "".join("#" if x+d in plants else "." for d in range(-2,3)) in rules}
    t+=1
print(sum(plants))
