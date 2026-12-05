from pathlib import Path
digits="=-012"
columns=[]
for line in Path("input.txt").read_text().splitlines():
    for i,c in enumerate(reversed(line.strip())):
        if i==len(columns):columns.append(0)
        columns[i]+=digits.index(c)-2
out=[];carry=0
for x in columns:
    v=x+carry; r=(v+2)%5-2;out.append(digits[r+2]);carry=(v-r)//5
while carry:
    r=(carry+2)%5-2;out.append(digits[r+2]);carry=(carry-r)//5
print("".join(reversed(out)).lstrip("0") or "0")
