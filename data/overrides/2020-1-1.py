from pathlib import Path
seen=set()
for n in map(int,Path('input.txt').read_text().split()):
    if 2020-n in seen:
        print(n*(2020-n));break
    seen.add(n)
