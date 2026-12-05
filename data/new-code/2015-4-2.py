"""Local Advent of Code hash-prefix puzzle."""
from hashlib import md5
from itertools import count
from pathlib import Path
key = Path('input.txt').read_bytes().strip()
prefix = '0' * (2 + 4)
for i in count(1):
    if md5(key + str(i).encode()).hexdigest().startswith(prefix):
        print(i)
        break
