# 2019 Day 11 Part 2: Space Police
# Original story: https://adventofcode.com/2019/day/11
# Problem: Render registration from starting white panel.
# Approach: Run with origin white and display final white cells.
# Provenance: third-party data from Benjamin Soyka (MIT); https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a @ a64eb666f9ebdb2235533d96e65f77b07406775a; license notice in source
# Version: 26.5.1

# Glyph data only: Benjamin Soyka, advent-of-code-ocr
# https://github.com/bsoyka/advent-of-code-ocr/tree/a64eb666f9ebdb2235533d96e65f77b07406775a
# MIT License
#
# Copyright (c) 2020, 2025 Benjamin Soyka
#
# Permission is hereby granted, free of charge, to any person obtaining a copy of
# this software and associated documentation files (the "Software"), to deal in
# the Software without restriction, including without limitation the rights to
# use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
# the Software, and to permit persons to whom the Software is furnished to do so,
# subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in all
# copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
# FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
# COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
# IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
# CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
GLYPHS={'.##.\n#..#\n#..#\n####\n#..#\n#..#': 'A', '###.\n#..#\n###.\n#..#\n#..#\n###.': 'B', '.##.\n#..#\n#...\n#...\n#..#\n.##.': 'C', '####\n#...\n###.\n#...\n#...\n####': 'E', '####\n#...\n###.\n#...\n#...\n#...': 'F', '.##.\n#..#\n#...\n#.##\n#..#\n.###': 'G', '#..#\n#..#\n####\n#..#\n#..#\n#..#': 'H', '###\n.#.\n.#.\n.#.\n.#.\n###': 'I', '..##\n...#\n...#\n...#\n#..#\n.##.': 'J', '#..#\n#.#.\n##..\n#.#.\n#.#.\n#..#': 'K', '#...\n#...\n#...\n#...\n#...\n####': 'L', '.##.\n#..#\n#..#\n#..#\n#..#\n.##.': 'O', '###.\n#..#\n#..#\n###.\n#...\n#...': 'P', '###.\n#..#\n#..#\n###.\n#.#.\n#..#': 'R', '.###\n#...\n#...\n.##.\n...#\n###.': 'S', '#..#\n#..#\n#..#\n#..#\n#..#\n.##.': 'U', '#...\n#...\n.#.#\n..#.\n..#.\n..#.': 'Y', '####\n...#\n..#.\n.#..\n#...\n####': 'Z'}

from pathlib import Path
from collections import deque
import sys
part=2

class Machine:
    def __init__(self, memory, ip=0, base=0):
        self.m=memory; self.ip=ip; self.base=base
    def fork(self):
        return Machine(self.m.copy(),self.ip,self.base)
    def get(self,a):
        if a<0:raise ValueError('Negative memory address')
        return self.m.get(a,0)
    def run(self,queue):
        # Return on every output, input block, or halt. A block consumes no input.
        while True:
            ins=self.get(self.ip);op=ins%100
            def addr(k,write=False):
                m=ins//(10**(k+1))%10; raw=self.get(self.ip+k)
                if m==0:a=raw
                elif m==2:a=raw+self.base
                elif m==1 and not write:a=self.ip+k
                else:raise ValueError('Invalid parameter mode')
                if a<0:raise ValueError('Negative memory address')
                return a
            def read(k):return self.get(addr(k))
            if op==99:return 'halt',None
            if op in (1,2,7,8):
                a,b=read(1),read(2)
                self.m[addr(3,True)]={1:lambda:a+b,2:lambda:a*b,7:lambda:int(a<b),8:lambda:int(a==b)}[op]()
                self.ip+=4
            elif op==3:
                if not queue:return 'input',None
                self.m[addr(1,True)]=queue.popleft();self.ip+=2
            elif op==4:
                v=read(1);self.ip+=2;return 'out',v
            elif op in (5,6):
                take=bool(read(1))==(op==5)
                self.ip=read(2) if take else self.ip+3
            elif op==9:self.base+=read(1);self.ip+=2
            else:raise ValueError(f'Invalid opcode {op}')
program=list(map(int,Path('input.txt').read_text().strip().split(',')))
vm=Machine(dict(enumerate(program)))

q=deque();board={(0,0):1} if part==2 else {};painted=set()
x=y=face=0;dirs=[(0,-1),(1,0),(0,1),(-1,0)];pending=None
while True:
    e,v=vm.run(q)
    if e=='halt':break
    if e=='input':q.append(board.get((x,y),0));continue
    if v not in (0,1):raise ValueError('Invalid paint/turn code')
    if pending is None:pending=v
    else:
        board[x,y]=pending;painted.add((x,y));pending=None
        face=(face+(1 if v else -1))%4;dx,dy=dirs[face];x+=dx;y+=dy
if pending is not None:raise ValueError('Incomplete paint/turn pair')
if part==1:print(len(painted))
else:
    white=[p for p,v in board.items() if v]
    if not white:print('');raise SystemExit
    xs,ys=zip(*white);lo,hi=min(xs),max(xs)
    rows=[''.join('#' if board.get((i,j),0) else '.' for i in range(lo,hi+1)) for j in range(min(ys),max(ys)+1)]
    def decode():
        if len(rows)!=6 or '--raster' in sys.argv:return None
        answer=[];i=0
        while i<len(rows[0]):
            if all(row[i]=='.' for row in rows):i+=1;continue
            j=i+1
            while j<len(rows[0]) and any(row[j]=='#' for row in rows):j+=1
            a=GLYPHS.get('\n'.join(row[i:j] for row in rows))
            if not a:return None
            answer.append(a);i=j
        return ''.join(answer)
    print(decode() or '\n'.join(rows))
