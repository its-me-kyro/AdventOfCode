// 2019 Day 21 Part 1: Springdroid Adventure
// Original story: https://adventofcode.com/2019/day/21
// Problem: Program robot to jump safely over holes.
// Approach: Construct Boolean logic for landing D and hole in A/B/C; translate to SpringScript and run WALK.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 1;
const fs=require('node:fs');
function program(){return fs.readFileSync('input.txt','utf8').trim().split(',').map(BigInt);}
function run(code, inputs=[]){
  const mem=new Map(code.map((x,i)=>[BigInt(i),x]));
  let ip=0n,base=0n,read=0;const output=[];
  const get=p=>{if(p<0n)throw new Error('Negative memory address');return mem.get(p)??0n;};
  const put=(p,v)=>{if(p<0n)throw new Error('Negative memory address');mem.set(p,v);};
  const address=(k,dest=false)=>{
    const mode=get(ip)/(10n**(k+1n))%10n,v=get(ip+k);
    if(mode===0n)return v;
    if(mode===2n)return base+v;
    if(mode===1n&&!dest)return ip+k;
    throw new Error('Invalid parameter mode');
  };
  for(;;){
    const op=Number(get(ip)%100n),a=()=>get(address(1n)),b=()=>get(address(2n));
    switch(op){
      case 99:return output;
      case 1:put(address(3n,true),a()+b());ip+=4n;break;
      case 2:put(address(3n,true),a()*b());ip+=4n;break;
      case 3:if(read>=inputs.length)throw new Error('Missing Intcode input');put(address(1n,true),BigInt(inputs[read++]));ip+=2n;break;
      case 4:output.push(a());ip+=2n;break;
      case 5:ip=a()!==0n?b():ip+3n;break;
      case 6:ip=a()===0n?b():ip+3n;break;
      case 7:put(address(3n,true),BigInt(a()<b()));ip+=4n;break;
      case 8:put(address(3n,true),BigInt(a()===b()));ip+=4n;break;
      case 9:base+=a();ip+=2n;break;
      default:throw new Error('Invalid Intcode opcode '+op+' at '+ip);
    }
  }
}

let script='NOT A J\nNOT B T\nOR T J\nNOT C T\nOR T J\nAND D J\n';
script+=PART===2?'NOT E T\nNOT T T\nOR H T\nAND T J\nRUN\n':'WALK\n';
const out=run(program(),[...script].map(c=>c.charCodeAt(0)));
if(!out.length||out.at(-1)<=255n)throw new Error('No damage value: '+out.filter(n=>n>=0n&&n<128n).map(n=>String.fromCharCode(Number(n))).join(''));
console.log(out.at(-1).toString());
