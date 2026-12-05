from collections import Counter
from pathlib import Path
part = 2
rows = [s for s in Path("input.txt").read_text().splitlines() if s]
if rows and any(len(s) != len(rows[0]) for s in rows):
    raise ValueError("Message rows must all have the same width")
answer = []
for column in zip(*rows):
    counts = Counter(column)
    answer.append(min(counts, key=lambda c: (-counts[c] if part==1 else counts[c], c)))
print("".join(answer))
