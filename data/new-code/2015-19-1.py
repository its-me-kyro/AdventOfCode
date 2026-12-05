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
