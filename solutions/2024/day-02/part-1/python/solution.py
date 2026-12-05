# 2024 Day 2 Part 1: Red-Nosed Reports
# Original story: https://adventofcode.com/2024/day/2
# Problem: Count reports with monotonic differences of magnitude 1–3.
# Approach: Compute consecutive differences and check all in 1..3 or -3..-1.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 1
text = Path("input.txt").read_text().strip()
a=[list(map(int,l.split())) for l in text.splitlines()]
def safe(r):
    d=[b-a for a,b in zip(r,r[1:])];return all(1<=x<=3 for x in d) or all(-3<=x<=-1 for x in d)
print(sum(safe(r) or PART==2 and any(safe(r[:i]+r[i+1:]) for i in range(len(r))) for r in a))
