# 2021 Day 16 Part 1: Packet Decoder
# Original story: https://adventofcode.com/2021/day/16
# Problem: Sum version numbers in binary packet tree.
# Approach: Convert hex to bits, recursively parse literal/operator packets by declared length or count.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
from math import prod

PART = 1
text = Path('input.txt').read_text().strip()
bits = ''.join(f'{int(c, 16):04b}' for c in text)
pos = 0
def read(n):
    global pos
    if pos+n > len(bits):
        raise ValueError('Truncated packet')
    x = int(bits[pos:pos+n], 2)
    pos += n
    return x

def packet():
    global pos
    versions, kind = read(3), read(3)
    if kind == 4:
        val = 0
        while True:
            more = read(1)
            val = 16*val + read(4)
            if not more:
                return versions, val
    vals = []
    def child():
        nonlocal versions
        v, x = packet()
        versions += v
        vals.append(x)
    if read(1):
        count = read(11)
        for _ in range(count):
            child()
    else:
        size = read(15)
        end = pos + size
        if end > len(bits):
            raise ValueError('Truncated operator payload')
        while pos < end:
            child()
        if pos != end:
            raise ValueError('Subpacket exceeds operator payload')
    if not vals:
        raise ValueError('Empty operator')
    if kind in (5, 6, 7):
        if len(vals) != 2:
            raise ValueError('Comparison requires two operands')
        a, b = vals
        return versions, int(a>b if kind==5 else a<b if kind==6 else a==b)
    return versions, (sum(vals) if kind==0 else prod(vals) if kind==1 else min(vals) if kind==2 else max(vals))

v, value = packet()
if '1' in bits[pos:]:
    raise ValueError('Nonzero bits after outer packet')
print(v if PART==1 else value)
