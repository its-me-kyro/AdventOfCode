from pathlib import Path
PART = 1
text = Path("input.txt").read_text()
import re
ranges, ids = re.split(r'\n\s*\n', text.strip(), maxsplit=1)
merged=[]
for lo,hi in sorted(tuple(map(int,s.split('-'))) for s in ranges.splitlines()):
    if merged and lo<=merged[-1][1]+1: merged[-1][1]=max(hi,merged[-1][1])
    else: merged.append([lo,hi])
print(sum(any(lo<=int(v)<=hi for lo,hi in merged) for v in ids.split()) if PART==1 else sum(hi-lo+1 for lo,hi in merged))
