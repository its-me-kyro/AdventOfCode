# 2016 Day 9 Part 1: Explosives in Cyberspace
# Original story: https://adventofcode.com/2016/day/9
# Problem: Find decompressed length without recursion.
# Approach: Parse marker lengths and repetition counts; add A*B and skip consumed bytes.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
import re
part = 1
encoded = "".join(Path("input.txt").read_text().split())
# An explicit stack closes marker ranges without recursion or expanded copies.
marker = re.compile(r"\(([0-9]+)x([0-9]+)\)")
stack = [(len(encoded), 1, 0)]
pos = 0
while True:
    end, factor, subtotal = stack[-1]
    if pos == end:
        stack.pop()
        if not stack:
            print(subtotal)
            break
        outer_end, outer_factor, outer_total = stack.pop()
        stack.append((outer_end, outer_factor, outer_total + factor * subtotal))
    elif encoded[pos] == "(":
        m = marker.match(encoded, pos, end)
        if not m:
            raise ValueError("Invalid repetition marker")
        length, count = map(int,m.groups())
        pos = m.end()
        if pos + length > end:
            raise ValueError("Marker crosses the enclosing range")
        if part == 1:
            stack[-1] = (end, factor, subtotal + length*count)
            pos += length
        else:
            stack.append((pos+length, count, 0))
    else:
        following = encoded.find("(",pos,end)
        following = end if following < 0 else following
        stack[-1] = end,factor,subtotal+following-pos
        pos = following
