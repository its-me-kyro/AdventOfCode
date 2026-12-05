from pathlib import Path
text = Path("input.txt").read_text().strip()
ids=sorted(int(s.translate(str.maketrans('FBLR','0101')),2) for s in text.splitlines())
print(max(ids))
