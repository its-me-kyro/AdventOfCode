# 2025 Day 11 Part 2: Reactor
# Original story: https://adventofcode.com/2025/day/11
# Problem: Count paths from svr to out visiting dac and fft.
# Approach: DP with two-bit visited mask; accept out only when both flags set.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 2
text = Path("input.txt").read_text()
from functools import lru_cache
graph={a: b.split() for a,b in (line.split(':',1) for line in text.splitlines() if line.strip())}
@lru_cache(None)
def count(v,mask):
    if v=='dac':mask|=1
    if v=='fft':mask|=2
    if v=='out':return int(PART==1 or mask==3)
    return sum(count(w,mask) for w in graph.get(v,[]))
print(count('you' if PART==1 else 'svr',0))
