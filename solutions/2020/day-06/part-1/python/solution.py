# 2020 Day 6 Part 1: Custom Customs
# Original story: https://adventofcode.com/2020/day/6
# Problem: Sum group counts of any yes answer.
# Approach: Union character sets within each group.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
import re
groups=[list(map(set,b.split())) for b in re.split(r'\n\s*\n',text)]
print(sum(len(set.union(*g)) for g in groups))
