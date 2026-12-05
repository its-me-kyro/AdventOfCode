# 2020 Day 2 Part 1: Password Philosophy
# Original story: https://adventofcode.com/2020/day/2
# Problem: Count passwords satisfying character count bounds.
# Approach: Parse min-max letter and count occurrences.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
import re
rows = [(int(a),int(b),ch,pw) for a,b,ch,pw in re.findall(r'(\d+)-(\d+) ([a-z]): ([a-z]+)', text)]
print(sum(a <= pw.count(ch) <= b for a,b,ch,pw in rows))
