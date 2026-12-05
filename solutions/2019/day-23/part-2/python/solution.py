# 2019 Day 23 Part 2: Category Six
# Original story: https://adventofcode.com/2019/day/23
# Problem: Find repeated NAT y value.
# Approach: Track true network idleness, inject last NAT packet into node zero, compare consecutive injected y values.
# Provenance: New AI-authored implementation; see validation notes
# Version: 26.5.1

PART = 2
from pathlib import Path
from collections import defaultdict, deque
import argparse

class NIC:
    def __init__(self, program, address):
        self.mem=defaultdict(int,enumerate(program));self.pc=self.base=0
        self.queue=deque([address]);self.partial=[];self.halted=False

    def run(self):
        activity=False
        supplied_idle_value=False
        while not self.halted:
            op=self.mem[self.pc]
            if op<0:raise ValueError('negative instruction')
            opcode=op%100
            def ref(i,write=False):
                mode=op//(10**(i+1))%10
                v=self.mem[self.pc+i]
                if mode==2:v+=self.base
                elif mode==1 and not write:v=self.pc+i
                elif mode!=0:raise ValueError('invalid parameter mode')
                if v<0:raise ValueError('negative address')
                return v
            def load(i):return self.mem[ref(i)]
            if opcode in (1,2,7,8):
                a,b=load(1),load(2)
                self.mem[ref(3,True)]={1:lambda:a+b,2:lambda:a*b,7:lambda:int(a<b),8:lambda:int(a==b)}[opcode]()
                self.pc+=4
            elif opcode==3:
                if self.queue:val=self.queue.popleft();activity=True
                elif supplied_idle_value:return None,activity,True
                else:val=-1;supplied_idle_value=True
                self.mem[ref(1,True)]=val;self.pc+=2
            elif opcode==4:
                self.partial.append(load(1));activity=True;self.pc+=2
                if len(self.partial)==3:
                    packet=tuple(self.partial);self.partial.clear()
                    return packet,activity,False
            elif opcode in (5,6):
                self.pc=load(2) if bool(load(1))==(opcode==5) else self.pc+3
                if self.pc<0:raise ValueError('negative instruction address')
            elif opcode==9:self.base+=load(1);self.pc+=2
            elif opcode==99:self.halted=True
            else:raise ValueError(f'unknown opcode {opcode}')
        return None,activity,not self.partial

def main():
    p=argparse.ArgumentParser();p.add_argument('--nodes',type=int,default=50)
    a=p.parse_args()
    if not 1<=a.nodes<=254:p.error('expected 1–254 nodes')
    program=list(map(int,Path('input.txt').read_text().strip().split(',')))
    nodes=[NIC(program,i) for i in range(a.nodes)]
    latest=None;last_y=None
    while True:
        no_activity=True;all_waiting=True
        for vm in nodes:
            packet,moved,waiting=vm.run()
            no_activity &= not moved;all_waiting &= waiting
            if packet is None:continue
            addr,x,y=packet
            if addr==255:
                if PART==1:print(y);return
                latest=(x,y)
            elif 0<=addr<len(nodes) and not nodes[addr].halted:nodes[addr].queue.extend((x,y))
            else:raise ValueError('invalid destination')
        if all(vm.halted for vm in nodes):raise ValueError('all nodes halted without answer')
        if PART==2 and latest and all_waiting and no_activity and all(not vm.queue and not vm.partial for vm in nodes):
            if latest[1]==last_y:print(last_y);return
            if nodes[0].halted:raise ValueError('NAT cannot deliver to halted node')
            nodes[0].queue.extend(latest);last_y=latest[1]

if __name__=='__main__':main()
