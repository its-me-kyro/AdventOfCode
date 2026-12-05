PART = 2
from pathlib import Path
count = 0
for line in Path("input.txt").read_text().splitlines():
    words = line.split()
    keys = words if PART == 1 else ["".join(sorted(w)) for w in words]
    count += bool(words) and len(keys) == len(set(keys))
print(count)
