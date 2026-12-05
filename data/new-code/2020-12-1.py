from pathlib import Path
text = Path("input.txt").read_text().strip()
dirs={'N':1j,'S':-1j,'E':1,'W':-1}
def solve(waypoint):
    pos=0; v=10+1j if waypoint else 1
    for line in text.splitlines():
        op,n=line[0],int(line[1:])
        if op=='F': pos+=n*v
        elif op in 'LR': v*= (1j if op=='L' else -1j)**(n//90)
        elif waypoint: v+=dirs[op]*n
        else: pos+=dirs[op]*n
    return int(abs(pos.real)+abs(pos.imag))
print(solve(False))
