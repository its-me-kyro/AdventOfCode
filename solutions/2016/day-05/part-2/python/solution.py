# 2016 Day 5 Part 2: How About a Nice Game of Chess?
# Original story: https://adventofcode.com/2016/day/5
# Problem: Fill password positions specified by the sixth character.
# Approach: Accept positions 0–7 once and take seventh character as value.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from hashlib import md5
from itertools import count
from pathlib import Path

door = Path("input.txt").read_text().strip().encode()
digits = "0123456789abcdef"
answer = [] if 2 == 1 else [""] * 8
filled = 0
for index in count():
    digest = md5(door + str(index).encode()).digest()
    if digest[0] or digest[1] or digest[2] >= 16:
        continue
    position = digest[2]
    if 2 == 1:
        answer.append(digits[position])
    else:
        if position >= 8 or answer[position]:
            continue
        answer[position] = digits[digest[3] >> 4]
    filled += 1
    if filled == 8:
        print("".join(answer))
        break
