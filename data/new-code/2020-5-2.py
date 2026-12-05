from pathlib import Path
text = Path("input.txt").read_text().strip()
ids=sorted(int(s.translate(str.maketrans('FBLR','0101')),2) for s in text.splitlines())
print(next(a+1 for a,b in zip(ids,ids[1:]) if b-a==2))
