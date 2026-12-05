# 2015 Day 19 Part 1: Medicine for Rudolph
# Original story: https://adventofcode.com/2015/day/19
# Problem: Count distinct molecules after one substitution.
# Approach: Find every occurrence of each rule's left side and collect replacements in a set.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path

lines = [s.strip() for s in Path("input.txt").read_text().splitlines() if s.strip()]
molecule = lines.pop()
variants = set()
for rule in lines:
    before, after = rule.split(" => ")
    start = molecule.find(before)
    while start != -1:
        variants.add(molecule[:start] + after + molecule[start+len(before):])
        start = molecule.find(before, start+1)
print(len(variants))
