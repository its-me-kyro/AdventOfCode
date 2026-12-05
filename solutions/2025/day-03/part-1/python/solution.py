# 2025 Day 3 Part 1: Lobby
# Original story: https://adventofcode.com/2025/day/3
# Problem: Find maximum two-digit joltage from each battery bank in order.
# Approach: Choose largest possible first digit with at least one following digit; choose max suffix digit.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 1
text = Path("input.txt").read_text().strip()
ans=0;k=2 if PART==1 else 12
for s in text.splitlines():
    if len(s)<k:raise ValueError('bank too short')
    start=0;out=''
    for remaining in range(k,0,-1):
        end=len(s)-remaining+1;i=max(range(start,end),key=lambda i:s[i]);out+=s[i];start=i+1
    ans+=int(out)
print(ans)
