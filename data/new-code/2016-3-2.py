from pathlib import Path
PART = 2
text = Path("input.txt").read_text().strip()
a=[list(map(int,line.split())) for line in text.splitlines()]
def valid(t):
    x,y,z=sorted(t);return x+y>z
if PART==2:a=[t for i in range(0,len(a),3) for t in zip(*a[i:i+3])]
print(sum(map(valid,a)))
