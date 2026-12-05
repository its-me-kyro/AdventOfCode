# 2020 Day 19 Part 1: Monster Messages
# Original story: https://adventofcode.com/2020/day/19
# Problem: Count messages matching grammar rule zero.
# Approach: Memoized parser returning reachable end offsets for rule and start.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
import re
from functools import cache
rules_s,msgs=re.split(r'\n\s*\n',text);rules={}
for line in rules_s.splitlines():
    num,s=line.split(': '); rules[int(num)]=s.strip('"') if '"' in s else [tuple(map(int,alt.split())) for alt in s.split(' | ')]
def valid(msg):
    @cache
    def ends(rule,i):
        if i>=len(msg):return frozenset()
        r=rules[rule]
        if isinstance(r,str):return frozenset({i+1}) if msg[i]==r else frozenset()
        out=set()
        for seq in r:
            pos={i}
            for sub in seq:pos={j for k in pos for j in ends(sub,k)}
            out.update(pos)
        return frozenset(out)
    return len(msg) in ends(0,0)
print(sum(map(valid,msgs.splitlines())))
