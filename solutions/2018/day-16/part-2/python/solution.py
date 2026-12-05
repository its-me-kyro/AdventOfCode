# 2018 Day 16 Part 2: Chronal Classification
# Original story: https://adventofcode.com/2018/day/16
# Problem: Deduce opcode mapping and run program.
# Approach: Intersect candidate sets then solve one-to-one assignment and interpret.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2

from pathlib import Path
import re
# register mode flags and pure arithmetic operation
import operator as op
OPS = {
    "addr": (1,1,op.add), "addi": (1,0,op.add),
    "mulr": (1,1,op.mul), "muli": (1,0,op.mul),
    "banr": (1,1,op.and_), "bani": (1,0,op.and_),
    "borr": (1,1,op.or_), "bori": (1,0,op.or_),
    "setr": (1,0,lambda a,b:a), "seti": (0,0,lambda a,b:a),
    "gtir": (0,1,op.gt), "gtri": (1,0,op.gt), "gtrr": (1,1,op.gt),
    "eqir": (0,1,op.eq), "eqri": (1,0,op.eq), "eqrr": (1,1,op.eq),
}
def apply(opcode, r, a,b,c):
    m,n,fn = OPS[opcode]
    if not(0<=c<len(r)) or m and not(0<=a<len(r)) or n and not(0<=b<len(r)):
        return False
    r[c]=int(fn(r[a] if m else a, r[b] if n else b))
    return True

numbers = lambda line: list(map(int, re.findall(r"-?\d+",line)))
lines = Path("input.txt").read_text().splitlines()
samples, program = [], []
i=0
while i<len(lines):
    line=lines[i].strip()
    if not line:
        i+=1; continue
    if line.startswith("Before"):
        before, instr, after = map(numbers, lines[i:i+3])
        samples.append((before,instr,after)); i+=3
    else:
        program.append(numbers(line));i+=1
possible = [set(OPS) for _ in OPS]
count = 0
for before, (code,a,b,c), after in samples:
    same = set()
    for op in OPS:
        r=before.copy()
        if apply(op,r,a,b,c) and r==after:
            same.add(op)
    count += len(same)>=3
    possible[code] &= same

if PART==1:
    print(count)
else:
    answers = []
    def solve(assigned,used):
        if len(answers)>1:
            return
        if len(assigned)==len(possible):
            answers.append(assigned.copy());return
        code=min((i for i in range(len(possible)) if i not in assigned),key=lambda i:len(possible[i]-used))
        for op in sorted(possible[code]-used):
            assigned[code] = op
            solve(assigned,used|{op})
            del assigned[code]
            if len(answers)>1:break
    solve({},set())
    if len(answers)!=1:
        raise ValueError("Opcode mapping is ambiguous" if answers else "Inconsistent opcode samples")
    r=[0]*4
    for code,a,b,c in program:
        if not apply(answers[0][code],r,a,b,c):
            raise ValueError("Invalid register operand")
    print(r[0])
