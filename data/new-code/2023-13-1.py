from pathlib import Path

PART = 1
def axes(lines,k):
    for at in range(1,len(lines)):
        errors=0
        for a,b in zip(reversed(lines[:at]),lines[at:]):
            errors += sum(x!=y for x,y in zip(a,b))
            if errors>k:
                break
        if errors==k:
            yield at
def pattern_score(grid):
    allowed=PART-1
    vals=[100*r for r in axes(grid,allowed)] + list(axes(list(zip(*grid)),allowed))
    if len(vals)!=1:
        raise ValueError(f"expected one reflection, got {vals}")
    return vals[0]
blocks=Path("input.txt").read_text().strip().split('\n\n')
print(sum(pattern_score(block.splitlines()) for block in blocks if block.strip()))
