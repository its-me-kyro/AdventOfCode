# 2024 Day 3 Part 2: Mull It Over
# Original story: https://adventofcode.com/2024/day/3
# Problem: Respect do() and don't() toggles.
# Approach: Scan instruction tokens in order with enabled Boolean state.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 2
text = Path("input.txt").read_text().strip()
import re
ans=0;on=True
for m in re.finditer(r"mul\(([0-9]{1,3}),([0-9]{1,3})\)|do\(\)|don't\(\)",text):
    if m.group()=='do()':on=True
    elif m.group()=="don't()":on=False
    elif PART==1 or on:ans+=int(m[1])*int(m[2])
print(ans)
