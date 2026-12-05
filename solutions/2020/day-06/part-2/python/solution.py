# 2020 Day 6 Part 2: Custom Customs
# Original story: https://adventofcode.com/2020/day/6
# Problem: Count unanimous yes answers.
# Approach: Intersect per-person sets.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
import re
groups=[list(map(set,b.split())) for b in re.split(r'\n\s*\n',text)]
print(sum(len(set.intersection(*g)) for g in groups))
