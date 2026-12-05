# 2023 Day 2 Part 1: Cube Conundrum
# Original story: https://adventofcode.com/2023/day/2
# Problem: Sum IDs of games possible with given cube limits.
# Approach: Parse draws, compare maximum of each color to limits.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
PART = 1
text = Path("input.txt").read_text().strip()
import re
ans=0
for line in text.splitlines():
    game,draws=line.split(':');m={c:0 for c in ('red','green','blue')}
    for count,color in re.findall(r'(\d+) (red|green|blue)',draws):m[color]=max(m[color],int(count))
    if PART==1:ans+=int(game.split()[1]) if all(m[c]<=v for c,v in zip(('red','green','blue'),(12,13,14))) else 0
    else:ans+=m['red']*m['green']*m['blue']
print(ans)
