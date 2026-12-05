from pathlib import Path
text = Path("input.txt").read_text().strip()
import re
rows = [(int(a),int(b),ch,pw) for a,b,ch,pw in re.findall(r'(\d+)-(\d+) ([a-z]): ([a-z]+)', text)]
print(sum((pw[a-1]==ch) != (pw[b-1]==ch) for a,b,ch,pw in rows))
