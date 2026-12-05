# 2016 Day 7 Part 1: Internet Protocol Version 7
# Original story: https://adventofcode.com/2016/day/7
# Problem: Count addresses with TLS support.
# Approach: Split bracketed and unbracketed segments; require ABBA outside and none inside.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import re
part = 1
def contains_abba(s):
    return any(a!=b and a==d and b==c for a,b,c,d in zip(s,s[1:],s[2:],s[3:]))
def abas(s):
    return {(a,b) for a,b,c in zip(s,s[1:],s[2:]) if a==c and a!=b}
def supports(line):
    segments = re.split(r"[\[\]]", line)
    outside, inside = segments[::2], segments[1::2]
    if part == 1:
        return any(map(contains_abba,outside)) and not any(map(contains_abba,inside))
    inverse = {(b,a) for s in inside for a,b in abas(s)}
    return any(abas(s) & inverse for s in outside)
print(sum(supports(line) for line in Path("input.txt").read_text().splitlines() if line))
