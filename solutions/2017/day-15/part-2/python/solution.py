# 2017 Day 15 Part 2: Dueling Generators
# Original story: https://adventofcode.com/2017/day/15
# Problem: Use filtered generators and 5 million pairs.
# Approach: Skip A values not divisible by 4 and B not divisible by 8 before comparing.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
import re,sys
a,b=map(int,re.findall(r'\d+',Path('input.txt').read_text()))
n=int(sys.argv[sys.argv.index('--pairs')+1]) if '--pairs' in sys.argv else (5000000 if PART==2 else 40000000)
mod=2147483647
matches=0
if PART==1:
    for _ in range(n):
        a=a*16807%mod;b=b*48271%mod
        matches+=(a&65535)==(b&65535)
else:
    for _ in range(n):
        a=a*16807%mod
        while a&3:a=a*16807%mod
        b=b*48271%mod
        while b&7:b=b*48271%mod
        matches+=(a&65535)==(b&65535)
print(matches)
