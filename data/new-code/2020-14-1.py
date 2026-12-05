from pathlib import Path
text = Path("input.txt").read_text().strip()
import re
mem={}
for line in text.splitlines():
    if line.startswith('mask'):
        mask=line.split(' = ')[1]; a=int(mask.replace('X','1'),2); b=int(mask.replace('X','0'),2)
    else:
        addr,v=map(int,re.findall(r'\d+',line));mem[addr]=(v&a)|b
print(sum(mem.values()))
