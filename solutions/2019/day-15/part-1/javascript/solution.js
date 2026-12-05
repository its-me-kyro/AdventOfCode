// 2019 Day 15 Part 1: Oxygen System
// Original story: https://adventofcode.com/2019/day/15
// Problem: Find shortest path to oxygen system.
// Approach: Explore maze by cloning VM state or DFS with reverse moves; BFS on mapped cells.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const part=1, source=require('fs').readFileSync('input.txt','utf8').trim().split(',').map(BigInt);
class Machine{
 constructor(memory,ip=0n,base=0n){this.m=memory;this.ip=ip;this.base=base;}
 fork(){return new Machine(new Map(this.m),this.ip,this.base);}
 get(a){if(a<0n)throw Error('Negative memory address');return this.m.get(a)??0n;}
 run(q){
  for(;;){
   const ins=this.get(this.ip), op=Number(ins%100n);
   const addr=(k,write=false)=>{const z=BigInt(k),m=ins/(10n**(z+1n))%10n,raw=this.get(this.ip+z);let a;if(m===0n)a=raw;else if(m===2n)a=raw+this.base;else if(m===1n&&!write)a=this.ip+z;else throw Error('Invalid parameter mode');if(a<0n)throw Error('Negative memory address');return a;};
   const read=k=>this.get(addr(k));
   if(op===99)return ['halt',null];
   if([1,2,7,8].includes(op)){
    const a=read(1),b=read(2);this.m.set(addr(3,true),op===1?a+b:op===2?a*b:op===7?BigInt(a<b):BigInt(a===b));this.ip+=4n;
   }else if(op===3){if(!q.length)return ['input',null];this.m.set(addr(1,true),q.shift());this.ip+=2n;
   }else if(op===4){const a=read(1);this.ip+=2n;return ['out',a];
   }else if(op===5||op===6){this.ip=(read(1)!==0n)===(op===5)?read(2):this.ip+3n;
   }else if(op===9){this.base+=read(1);this.ip+=2n;}
   else throw Error('Invalid opcode '+op);
  }
 }
}
const vm=new Machine(new Map(source.map((x,i)=>[BigInt(i),x])));
const key=(x,y)=>x+','+y;

const moves=[[0,-1],[0,1],[-1,0],[1,0]], todo=[[0,0,0,vm]], board=new Map([['0,0',1]]);
let oxygen=null,shortest=0;
for(let j=0;j<todo.length;j++){
 const [x,y,d,machine]=todo[j];
 for(let i=0;i<4;i++){
  const [dx,dy]=moves[i],a=x+dx,b=y+dy,k=key(a,b);if(board.has(k))continue;
  const reply=machine.fork(),[e,v]=reply.run([BigInt(i+1)]);const s=Number(v);
  if(e!=='out'||![0,1,2].includes(s))throw Error('Invalid droid response');
  board.set(k,s);
  if(s){todo.push([a,b,d+1,reply]);if(s===2){oxygen=[a,b];shortest=d+1;}}
 }
}
if(!oxygen)throw Error('Oxygen system not found');
if(part===1)console.log(shortest);
else{
 const seen=new Set([key(...oxygen)]), wave=[[...oxygen,0]];let distance=0;
 for(let j=0;j<wave.length;j++){
  const [x,y,d]=wave[j];distance=d;
  for(const [dx,dy] of moves){const a=x+dx,b=y+dy,k=key(a,b);if(board.get(k)&&!seen.has(k)){seen.add(k);wave.push([a,b,d+1]);}}
 }
 console.log(distance);
}
