# 2016 Day 14 Part 1: One-Time Pad
# Original story: https://adventofcode.com/2016/day/14
# Problem: Find index of 64th valid key.
# Approach: Cache MD5 strings; test first triplet against matching quintuple within next 1000 hashes.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from argparse import ArgumentParser
from hashlib import md5
from pathlib import Path
import re

parser = ArgumentParser()
parser.add_argument("--keys", type=int, default=64)
parser.add_argument("--lookahead", type=int, default=1000)
parser.add_argument("--rounds", type=int, default=1)
params = parser.parse_args()
if min(params.keys, params.lookahead, params.rounds) < 1:
    parser.error("All parameters must be positive")
salt = Path("input.txt").read_text().strip().encode()
triple = re.compile(r"(.)\1{2}")
quint = re.compile(r"(.)\1{4}")

def features(index):
    value = md5(salt + str(index).encode()).hexdigest()
    for _ in range(1, params.rounds):
        value = md5(value.encode()).hexdigest()
    match = triple.search(value)
    return (int(match[1], 16) if match else -1, {int(c, 16) for c in quint.findall(value)})

width = params.lookahead + 1
ring = [features(i) for i in range(width)]
counts = [0] * 16

def adjust(chars, delta):
    for digit in chars:
        counts[digit] += delta

for _, chars in ring[1:]:
    adjust(chars, 1)
index = found = 0
while True:
    pos = index % width
    digit, _ = ring[pos]
    if digit >= 0 and counts[digit] > 0:
        found += 1
        if found == params.keys:
            print(index)
            break
    adjust(ring[(pos + 1) % width][1], -1)
    ring[pos] = features(index + width)
    adjust(ring[pos][1], 1)
    index += 1
