from pathlib import Path
text = Path("input.txt").read_text().strip()
import re
from functools import cache
rules={}
for line in text.splitlines():
    outer,inner=line.split(' bags contain ')
    rules[outer]=[(int(n),c) for n,c in re.findall(r'(\d+) (.+?) bags?',inner)]
@cache
def contains(c): return any(child=='shiny gold' or contains(child) for _,child in rules[c])
@cache
def count(c): return sum(n*(1+count(child)) for n,child in rules[c])
print(sum(contains(c) for c in rules))
