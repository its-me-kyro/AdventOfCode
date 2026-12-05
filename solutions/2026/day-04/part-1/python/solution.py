# 2026 Day 4 Part 1: Perilous Pier
# Original story: https://adventofcode.com/2026/day/4
# Problem: Sum shortest repeating patterns compatible with damaged barcodes.
# Approach: For each length k, check known characters in each residue class modulo k agree; return first valid k per barcode and sum.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 1
text = Path("input.txt").read_text().strip()
def shortest(s):
    # Known characters in equal residue classes must agree. Bitsets find conflicting distances.
    masks={};known=0
    for i,c in enumerate(s):
        if c!='?':masks[c]=masks.get(c,0)|(1<<i);known|=1<<i
    bad=bytearray(len(s)+1)
    for d in range(1,len(s)):
        if any((mask>>d)&(known^mask) for mask in masks.values()):
            # Every divisor of a conflicting distance is forbidden.
            k=1
            while k*k<=d:
                if d%k==0:bad[k]=bad[d//k]=1
                k+=1
    return next(k for k in range(1,len(s)+1) if not bad[k]) if s else 0
rows=text.splitlines();print(sum(map(shortest,rows)) if PART==1 else shortest(''.join(rows)))
