from pathlib import Path
PART = 1
text = Path("input.txt").read_text().strip()
from collections import Counter
from itertools import permutations
colors='roygbv';a=[colors.index(c) for c in text];distance=lambda p,q:(q-p)%6 or 6
if PART==1:print(sum(distance(p,q) for p,q in zip([0]+a,a)))
else:
    counts=Counter(a)
    print(max((sum(distance(p,q) for p,q in zip((0,)+order,order))+6*(len(a)-len(order)) for order in permutations(counts)),default=0))
