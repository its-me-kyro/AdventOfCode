# 2020 Day 19 Part 2: Monster Messages
# Original story: https://adventofcode.com/2020/day/19
# Problem: Use recursive rules 8 and 11.
# Approach: Use bounded-by-message-length chart parsing or recursive matching with progress.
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
if 8 in rules and 11 in rules:
    rules[8]=[(42,),(42,8)];rules[11]=[(42,31),(42,11,31)]
print(sum(map(valid,msgs.splitlines())))
