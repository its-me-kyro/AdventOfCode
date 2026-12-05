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
