# 2020 Day 2 Part 2: Password Philosophy
# Original story: https://adventofcode.com/2020/day/2
# Problem: Require exactly one specified position to match.
# Approach: XOR comparisons at one-based indices.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
import re
rows = [(int(a),int(b),ch,pw) for a,b,ch,pw in re.findall(r'(\d+)-(\d+) ([a-z]): ([a-z]+)', text)]
print(sum((pw[a-1]==ch) != (pw[b-1]==ch) for a,b,ch,pw in rows))
