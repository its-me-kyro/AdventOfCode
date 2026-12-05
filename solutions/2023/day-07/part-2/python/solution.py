# 2023 Day 7 Part 2: Camel Cards
# Original story: https://adventofcode.com/2023/day/7
# Problem: Treat J as joker for category and lowest rank for tie breaks.
# Approach: Add joker count to largest other group (all jokers special) then classify.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART=2
text=Path("input.txt").read_text()
from collections import Counter
order='23456789TJQKA' if PART==1 else 'J23456789TQKA'
def key(h):
 c=Counter(h)
 jokers=0 if PART==1 else c.pop('J',0)
 sig=sorted(c.values(),reverse=True) or [0]
 sig[0]+=jokers
 return sig,[order.index(x) for x in h]
hands=[(h,int(b)) for h,b in (l.split() for l in text.splitlines() if l.strip())]
print(sum(i*b for i,(h,b) in enumerate(sorted(hands,key=lambda pair:key(pair[0])),1)))
