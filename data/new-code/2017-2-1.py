from pathlib import Path
PART = 1
text = Path("input.txt").read_text().strip()
rows=[list(map(int,line.split())) for line in text.splitlines()]
if PART==1:print(sum(max(r)-min(r) for r in rows))
else:print(sum(next(a//b for i,a in enumerate(r) for j,b in enumerate(r) if i!=j and b and a%b==0) for r in rows))
