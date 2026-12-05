# 2020 Day 8 Part 2: Handheld Halting
# Original story: https://adventofcode.com/2020/day/8
# Problem: Repair one jmp/nop to terminate.
# Approach: Try each swap or use reverse reachability to exit; simulate repaired program.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

from pathlib import Path
text = Path("input.txt").read_text().strip()
program=[(op,int(n)) for op,n in (line.split() for line in text.splitlines())]
def run(swap=-1):
    i=acc=0; seen=set()
    while 0<=i<len(program) and i not in seen:
        seen.add(i);op,n=program[i]
        if i==swap: op={'nop':'jmp','jmp':'nop'}[op]
        if op=='acc': acc+=n
        i+=n if op=='jmp' else 1
    return i==len(program),acc
print(next(acc for i,(op,_) in enumerate(program) if op!="acc" for ok,acc in [run(i)] if ok))
