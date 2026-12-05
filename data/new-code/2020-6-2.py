from pathlib import Path
text = Path("input.txt").read_text().strip()
import re
groups=[list(map(set,b.split())) for b in re.split(r'\n\s*\n',text)]
print(sum(len(set.intersection(*g)) for g in groups))
