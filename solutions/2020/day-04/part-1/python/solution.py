# 2020 Day 4 Part 1: Passport Processing
# Original story: https://adventofcode.com/2020/day/4
# Problem: Count passports containing required fields.
# Approach: Split blank-line records and test required key subset.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
import re
passports=[dict(re.findall(r'(\w+):([^\s]+)',block)) for block in re.split(r'\n\s*\n',text)]
required=set('byr iyr eyr hgt hcl ecl pid'.split())
def valid(p):
    if not required <= p.keys(): return False
    def yr(k,a,b): return bool(re.fullmatch(r'[0-9]{4}',p[k])) and a<=int(p[k])<=b
    h=re.fullmatch(r'([0-9]+)(cm|in)',p['hgt'])
    return (yr('byr',1920,2002) and yr('iyr',2010,2020) and yr('eyr',2020,2030)
        and h is not None and (150<=int(h[1])<=193 if h[2]=='cm' else 59<=int(h[1])<=76)
        and re.fullmatch(r'#[0-9a-f]{6}',p['hcl']) is not None
        and p['ecl'] in 'amb blu brn gry grn hzl oth'.split()
        and re.fullmatch(r'[0-9]{9}',p['pid']) is not None)
print(sum(required<=p.keys() for p in passports))
