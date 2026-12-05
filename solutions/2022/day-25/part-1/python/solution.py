# 2022 Day 25 Part 1: Full of Hot Air
# Original story: https://adventofcode.com/2022/day/25
# Problem: Sum balanced base-five SNAFU numbers.
# Approach: Decode digits 2,1,0,-1,-2; encode sum by repeated division with carry for remainders 3/4.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
digits="=-012"
columns=[]
for line in Path("input.txt").read_text().splitlines():
    for i,c in enumerate(reversed(line.strip())):
        if i==len(columns):columns.append(0)
        columns[i]+=digits.index(c)-2
out=[];carry=0
for x in columns:
    v=x+carry; r=(v+2)%5-2;out.append(digits[r+2]);carry=(v-r)//5
while carry:
    r=(carry+2)%5-2;out.append(digits[r+2]);carry=(carry-r)//5
print("".join(reversed(out)).lstrip("0") or "0")
