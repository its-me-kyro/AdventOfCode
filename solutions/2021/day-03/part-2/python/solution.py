# 2021 Day 3 Part 2: Binary Diagnostic
# Original story: https://adventofcode.com/2021/day/3
# Problem: Find oxygen and CO2 ratings.
# Approach: Filter candidates column by column with prescribed majority/minority tie rules.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 2
text = Path("input.txt").read_text().strip()
a=text.splitlines();n=len(a[0])
if PART==1:
    g=int(''.join('1' if sum(r[i]=='1' for r in a)*2>=len(a) else '0' for i in range(n)),2);print(g*(g^((1<<n)-1)))
else:
    def rating(oxygen):
        b=a[:]
        for i in range(n):
            if len(b)==1:break
            ones=sum(r[i]=='1' for r in b);zeros=len(b)-ones
            c='1' if (not zeros or (ones and ((ones>=zeros) if oxygen else (ones<zeros)))) else '0'
            b=[r for r in b if r[i]==c]
        return int(b[0],2)
    print(rating(True)*rating(False))
