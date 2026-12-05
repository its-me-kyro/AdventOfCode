# 2017 Day 10 Part 1: Knot Hash
# Original story: https://adventofcode.com/2017/day/10
# Problem: Multiply first two elements after one circular reversal round.
# Approach: Reverse spans modulo 256 while updating position and skip.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
from functools import reduce
from operator import xor
import sys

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

part = 1
data = Path("input.txt").read_bytes().rstrip(b"\r\n")
if part == 1:
    args = sys.argv[1:]
    size = int(args[1]) if len(args)==2 and args[0]=="--size" else 256
    if size < 2 or args and not (len(args)==2 and args[0]=="--size"):
        raise ValueError("usage: solution.py [--size N]")
    lengths = list(map(int,data.split(b","))) if data.strip() else []
    result = sparse_hash(lengths, size, 1)
    print(result[0]*result[1])
else:
    print("".join(f"{byte:02x}" for byte in dense_hash(data)))
