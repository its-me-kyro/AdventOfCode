// 2021 Day 24 Part 1: Arithmetic Logic Unit
// Original story: https://adventofcode.com/2021/day/24
// Problem: Find largest valid 14-digit model number.
// Approach: Analyze repeated MONAD blocks as push/pop constraints on digit pairs; verify by interpreter.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('fs'), PART=1, R=['w','x','y','z'];
const template=`inp w
mul x 0
add x z
mod x 26
div z DIV
add x XADD
eql x w
eql x 0
mul y 0
add y 25
mul y x
add y 1
mul z y
mul y 0
add y w
add y YADD
mul y x
add z y`.split('\n').map(x=>x.split(' '));
const blocks=[];
for(const line of fs.readFileSync('input.txt','utf8').split(/\r?\n/)){
 if(!line.trim())continue;
 const a=line.trim().split(/\s+/), [op,v,w]=a;
 if(op==='inp')blocks.push([]);
 if(!blocks.length||!['inp','add','mul','div','mod','eql'].includes(op)||a.length!==(op==='inp'?2:3)
 ||!R.includes(v)||(w!==undefined&&!R.includes(w)&&!/^[-+]?\d+$/.test(w)))throw Error('invalid instruction');
 blocks.at(-1).push(a);
}
if(!blocks.length)throw Error('empty ALU program');
function run(block,reg,digit){
 const r=reg.slice();
 for(const [op,a,b] of block){
  const i=R.indexOf(a);
  if(op==='inp'){r[i]=BigInt(digit);continue;}
  const v=R.includes(b)?r[R.indexOf(b)]:BigInt(b);
  switch(op){
   case 'add':r[i]+=v;break;case 'mul':r[i]*=v;break;
   case 'div':if(v===0n)return null;r[i]/=v;break;
   case 'mod':if(r[i]<0n||v<=0n)return null;r[i]%=v;break;
   default:r[i]=r[i]===v?1n:0n;
  }
 }return r;
}
function optimize(){
 if(!blocks.every(b=>b.length===18&&b.every((a,i)=>a.length===template[i].length&&
 a.every((x,j)=>x===template[i][j]||(['DIV','XADD','YADD'].includes(template[i][j])&&!R.includes(x))))))return null;
 const params=blocks.map(b=>[4,5,15].map(j=>BigInt(b[j][2])));
 if(params.some(([div,ax,ay])=>ay<0n||ay>16n||!(div===1n&&ax>=10n||div===26n&&ax<0n)))return null;
 const pending=[],pairs=[];
 for(const [i,[div,ax,ay]] of params.entries())if(div===1n)pending.push([i,ay]);else {
  if(!pending.length)return null;
  const [j,v]=pending.pop();pairs.push([j,i,v+ax]);
 }
 if(pending.length)return null;
 const out=[];
 for(const [j,i,delta] of pairs){
  if(delta< -8n||delta>8n)throw Error('no accepted model number');
  const d=Number(delta),lo=Math.max(1,1-d),hi=Math.min(9,9-d);
  const a=PART===1?hi:lo;out[j]=a;out[i]=a+d;
 }
 return out.join('');
}
const digits=Array.from({length:9},(_,i)=>PART===1?9-i:i+1),dead=new Set();
let attempts=0;
function search(i,r){
 if(i===blocks.length)return r[3]===0n?'':null;
 const key=i+','+r.join(',');if(dead.has(key))return null;
 if(++attempts>250000)throw Error('generic ALU search exceeded 250000 states');
 for(const k of digits){
  const s=run(blocks[i],r,k);if(s===null)continue;
  const t=search(i+1,s);if(t!==null)return String(k)+t;
 }
 dead.add(key);return null;
}
const zero=[0n,0n,0n,0n],best=optimize()??search(0,zero);
if(best===null)throw Error('no accepted model number');
let regs=zero;
for(let i=0;i<blocks.length;i++){
 regs=run(blocks[i],regs,Number(best[i]));if(regs===null)throw Error('invalid candidate during verification');
}
if(regs[3]!==0n)throw Error('candidate failed independent ALU execution');
console.log(best);
