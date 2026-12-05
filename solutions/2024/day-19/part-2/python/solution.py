# 2024 Day 19 Part 2: Linen Layout
# Original story: https://adventofcode.com/2024/day/19
# Problem: Count all possible constructions.
# Approach: Sum DP counts for each matching prefix rather than Boolean reachability.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path

header, designs = Path("input.txt").read_text().split("\n\n", 1)
patterns = {p.strip() for p in header.split(",")}
if "" in patterns: raise ValueError("empty pattern")
trie = {}
for p in patterns:
    node=trie
    for c in p:
        node=node.setdefault(c,{})
    node[None]=True
answer=0
for s in designs.splitlines():
    s=s.strip()
    if not s: continue
    ways=[0]*(len(s)+1)
    ways[0]=1
    for i in range(len(s)):
        if not ways[i]: continue
        node=trie
        for j in range(i,len(s)):
            node=node.get(s[j])
            if node is None:break
            if None in node:ways[j+1]+=ways[i]
    answer+=int(ways[-1]>0) if PART==1 else ways[-1]
print(answer)
