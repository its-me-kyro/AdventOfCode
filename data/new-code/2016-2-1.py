from pathlib import Path
PART = 1
text = Path("input.txt").read_text().strip()
keys = ['123','456','789'] if PART==1 else ['  1  ',' 234 ','56789',' ABC ','  D  ']
x,y = (1,1) if PART==1 else (0,2)
answer=[]
for line in text.splitlines():
    for c in line:
        dx,dy={'U':(0,-1),'D':(0,1),'L':(-1,0),'R':(1,0)}[c]
        a,b=x+dx,y+dy
        if 0<=b<len(keys) and 0<=a<len(keys[b]) and keys[b][a]!=' ': x,y=a,b
    answer.append(keys[y][x])
print(''.join(answer))
