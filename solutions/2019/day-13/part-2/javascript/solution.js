// 2019 Day 13 Part 2: Care Package
// Original story: https://adventofcode.com/2019/day/13
// Problem: Win game automatically.
// Approach: Set memory zero to two; feed sign(ballX-paddleX) when input requested and track score.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const part=2, source=require('fs').readFileSync('input.txt','utf8').trim().split(',').map(BigInt);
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

if(part===2)vm.m.set(0n,2n);
const q=[],board=new Map(),triple=[];let score=0n,pad=0n,ball=0n;
for(;;){
 const [e,v]=vm.run(q);
 if(e==='halt')break;
 if(e==='input'){if(part===1)throw Error('Unexpected joystick request');q.push(BigInt(Number(ball>pad)-Number(ball<pad)));continue;}
 triple.push(v);
 if(triple.length===3){const [x,y,t]=triple;triple.length=0;if(x===-1n&&y===0n){score=t;continue;}
 board.set(key(x,y),t);if(t===3n)pad=x;if(t===4n)ball=x;}
}
if(triple.length)throw Error('Incomplete arcade output triple');
console.log(part===2?score.toString():Array.from(board.values()).filter(v=>v===2n).length);
