// 2017 Day 18 Part 2: Duet
// Original story: https://adventofcode.com/2017/day/18
// Problem: Count sends by program 1 in two communicating programs.
// Approach: Run two register machines with queues until both blocked or terminated.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const fs=require('node:fs');
const code=fs.readFileSync('input.txt','utf8').split(/\r?\n/).filter(s=>s.trim()).map(s=>s.trim().split(/\s+/));
class Program{
 constructor(id){this.r=new Map([['p',BigInt(id)]]);this.pc=0;this.sent=0;this.q=[];this.head=0;this.sound=null;}
 value(x){return /^[a-z]+$/.test(x)?this.r.get(x)??0n:BigInt(x);}
 step(other=null){
  if(this.pc<0||this.pc>=code.length)return [false,null];
  const [op,x,arg]=code[this.pc], y=arg===undefined?0n:this.value(arg);
  let jump=1;
  switch(op){
   case 'snd':this.sound=this.value(x);if(other){other.q.push(this.sound);this.sent++;}break;
   case 'rcv':
    if(other){
      if(this.head===this.q.length)return [false,null];
      this.r.set(x,this.q[this.head++]);
      if(this.head>1024&&this.head*2>this.q.length){this.q=this.q.slice(this.head);this.head=0;}
    }else if(this.value(x)!==0n)return [false,this.sound];
    break;
   case 'set':this.r.set(x,y);break;
   case 'add':this.r.set(x,this.value(x)+y);break;
   case 'mul':this.r.set(x,this.value(x)*y);break;
   case 'mod':this.r.set(x,this.value(x)%y);break;
   case 'jgz':if(this.value(x)>0n)jump=Number(y);break;
  }
  this.pc+=jump;return [true,null];
 }
}
const a=new Program(0), b=new Program(1);
if(PART===1){
 while(true){const [advanced,result]=a.step();if(result!==null){console.log(result.toString());break;}if(!advanced)throw Error('No sound recovered');}
} else {
 while(true){const [activeA]=a.step(b), [activeB]=b.step(a);if(!activeA&&!activeB)break;}
 console.log(b.sent);
}
