from itertools import groupby
from pathlib import Path
import sys

sequence = Path("input.txt").read_text().strip()
rounds = int(sys.argv[2]) if len(sys.argv) == 3 and sys.argv[1] == "--rounds" else 40
for _ in range(rounds):
    sequence = "".join(str(sum(1 for _ in run)) + digit for digit, run in groupby(sequence))
print(len(sequence))
