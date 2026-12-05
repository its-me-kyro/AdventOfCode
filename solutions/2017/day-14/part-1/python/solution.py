# 2017 Day 14 Part 1: Disk Defragmentation
# Original story: https://adventofcode.com/2017/day/14
# Problem: Count used squares in 128 knot-hash rows.
# Approach: Hash key-row, convert to 128 bits and sum popcounts.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
from functools import reduce
from operator import xor

def sparse_hash(lengths, size, rounds):
    ring = list(range(size))
    position = skip = 0
    for _ in range(rounds):
        for length in lengths:
            if not 0 <= length <= size:
                raise ValueError("invalid knot length")
            for i in range(length // 2):
                a, b = (position+i) % size, (position+length-1-i) % size
                ring[a], ring[b] = ring[b], ring[a]
            position = (position+length+skip) % size
            skip += 1
    return ring

def dense_hash(payload):
    ring = sparse_hash([*payload, 17, 31, 73, 47, 23], 256, 64)
    return [reduce(xor, ring[i:i+16]) for i in range(0, 256, 16)]

key=Path("input.txt").read_bytes().rstrip(b"\r\n")
rows=[dense_hash(key+b"-"+str(y).encode()) for y in range(128)]
if 1 == 1:
    print(sum(byte.bit_count() for row in rows for byte in row))
else:
    occupied={(8*b+i,y) for y,row in enumerate(rows) for b,v in enumerate(row)
              for i in range(8) if v & (128>>i)}
    regions=0
    while occupied:
        regions+=1
        todo=[occupied.pop()]
        while todo:
            x,y=todo.pop()
            for cell in ((x-1,y),(x+1,y),(x,y-1),(x,y+1)):
                if cell in occupied:
                    occupied.remove(cell)
                    todo.append(cell)
    print(regions)
