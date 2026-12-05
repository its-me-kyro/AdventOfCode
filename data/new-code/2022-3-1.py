from pathlib import Path
PART = 1
text = Path("input.txt").read_text().strip()
a=text.splitlines();score=lambda c:ord(c)-ord('a')+1 if c.islower() else ord(c)-ord('A')+27
if PART==1:groups=[(s[:len(s)//2],s[len(s)//2:]) for s in a]
else:groups=[a[i:i+3] for i in range(0,len(a),3)]
print(sum(score(next(iter(set.intersection(*(set(s) for s in g))))) for g in groups))
