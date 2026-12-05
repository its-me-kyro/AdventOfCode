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
