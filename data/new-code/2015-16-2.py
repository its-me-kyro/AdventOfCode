from pathlib import Path
import re

target = {'children': 3, 'cats': 7, 'samoyeds': 2, 'pomeranians': 3,
          'akitas': 0, 'vizslas': 0, 'goldfish': 5, 'trees': 3, 'cars': 2, 'perfumes': 1}

def matches(name, amount):
    expected = target[name]
    if 2 == 2:
        if name in ('cats', 'trees'):
            return amount > expected
        if name in ('pomeranians', 'goldfish'):
            return amount < expected
    return amount == expected

for line in Path('input.txt').read_text().splitlines():
    if not line.strip():
        continue
    heading, properties = line.split(':', 1)
    if all(matches(name, int(value)) for name, value in re.findall(r'(\w+):\s*(\d+)', properties)):
        print(int(heading.split()[-1]))
        break
else:
    raise ValueError('No candidate matches the readings')
