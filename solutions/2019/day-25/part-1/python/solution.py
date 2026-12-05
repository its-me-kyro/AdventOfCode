# 2019 Day 25 Part 1: Cryostasis
# Original story: https://adventofcode.com/2019/day/25
# Problem: Pass security checkpoint to obtain code.
# Approach: Explore text adventure with VM snapshots, collect safe items, test inventory subsets at checkpoint.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

"""Solve the local Intcode text adventure; never submit an answer."""
from pathlib import Path
from collections import deque
import re


class VM:
    def __init__(self, program):
        self.mem = dict(enumerate(program))
        self.ip = self.base = 0
        self.dead = False

    def copy(self):
        vm = VM([])
        vm.mem, vm.ip, vm.base, vm.dead = self.mem.copy(), self.ip, self.base, self.dead
        return vm

    def command(self, line=None):
        ins = deque(map(ord, line + '\n')) if line is not None else deque()
        out = []
        def get(a):
            if a < 0:
                raise ValueError('negative Intcode address')
            return self.mem.get(a, 0)
        for _ in range(2_000_000):
            i = get(self.ip)
            op = i % 100
            def addr(j, write=False):
                m = i // 10 ** (j + 1) % 10
                x = get(self.ip + j)
                if m == 0: return x
                if m == 1 and not write: return self.ip+j
                if m == 2: return self.base+x
                raise ValueError('invalid Intcode mode')
            def read(j):
                return get(addr(j))
            def save(j, v):
                a = addr(j, True)
                if a < 0: raise ValueError('negative Intcode address')
                self.mem[a] = v
            if op == 99:
                self.dead = True
                break
            if op == 3:
                if not ins: break
                save(1,ins.popleft())
                self.ip+=2
            elif op == 4:
                out.append(chr(read(1)))
                self.ip+=2
            elif op == 9:
                self.base+=read(1)
                self.ip+=2
            elif op in (5,6):
                self.ip=read(2) if bool(read(1)) == (op==5) else self.ip+3
            elif op in (1,2,7,8):
                a,b=read(1),read(2)
                save(3,{1:lambda:a+b,2:lambda:a*b,7:lambda:int(a<b),8:lambda:int(a==b)}[op]())
                self.ip+=4
            else:
                raise ValueError('unknown Intcode opcode')
        else:
            raise TimeoutError('Intcode command did not return to its prompt')
        return ''.join(out)


def room(t):
    matches=list(re.finditer(r'^== (.+) ==$',t,re.M))
    if not matches: raise ValueError('no room in adventure output: '+t)
    name=matches[-1][1]
    doors,items=[],[]
    dest=None
    for line in t[matches[-1].end():].splitlines():
        if line=='Doors here lead:': dest=doors
        elif line=='Items here:': dest=items
        elif line.startswith('- ') and dest is not None: dest.append(line[2:])
        elif line: dest=None
    return name,doors,items


def code(t):
    m=re.search(r'typing (\d+) on the keypad',t)
    return m[1] if m else None


def solve(program):
    blocked={'infinite loop','giant electromagnet','escape pod','molten lava','photons'}
    start=VM(program)
    text=start.command()
    if code(text): return code(text)
    origin,_,_=room(text)
    graph, found, items = {}, {origin}, {}
    frontier=deque([(start,text)])
    pressure=None
    checkpoint='Security Checkpoint'
    while frontier:
        vm,text=frontier.popleft()
        name,doors,objects=room(text)
        graph[name]={}
        for item in objects:
            if item in blocked: continue
            test=vm.copy()
            try:
                if f'You take the {item}.' not in test.command('take '+item) or test.dead: continue
                if f'You drop the {item}.' not in test.command('drop '+item) or test.dead: continue
            except TimeoutError:
                continue
            items[item]=name
        for direction in doors:
            nxt=vm.copy()
            result=nxt.command(direction)
            if code(result): return code(result)
            if 'Alert!' in result or 'ejected back' in result:
                if name==checkpoint: pressure=direction
                continue
            if nxt.dead: continue
            dest,_,_=room(result)
            graph[name][direction]=dest
            if dest not in found:
                found.add(dest)
                frontier.append((nxt,result))
    if pressure is None: raise ValueError('pressure floor not found')
    active=start.copy()
    position=origin
    def walk(goal):
        nonlocal position
        q=deque([(position,[])])
        visited={position}
        while q:
            name,path=q.popleft()
            if name==goal:
                for d in path: active.command(d)
                position=goal
                return
            for d,dest in graph[name].items():
                if dest not in visited:
                    visited.add(dest)
                    q.append((dest,path+[d]))
        raise ValueError('no route to '+goal)
    names=list(items)
    for item,name in items.items():
        walk(name)
        if f'You take the {item}.' not in active.command('take '+item):
            raise ValueError('could not collect '+item)
    walk(checkpoint)
    for item in names:
        if f'You drop the {item}.' not in active.command('drop '+item):
            raise ValueError('could not drop '+item)
    prev=0
    for i in range(1<<len(names)):
        mask=i^(i>>1)
        if i:
            change=mask^prev
            item=names[change.bit_length()-1]
            op='take' if mask&change else 'drop'
            if f'You {op} the {item}.' not in active.command(op+' '+item):
                raise ValueError('inventory command failed')
        result=active.command(pressure)
        if code(result): return code(result)
        if active.dead: raise ValueError('adventure ended without a passcode')
        prev=mask
    raise ValueError('no inventory satisfies the pressure floor')


if __name__=='__main__':
    print(solve(list(map(int,Path('input.txt').read_text().strip().split(',')))))
