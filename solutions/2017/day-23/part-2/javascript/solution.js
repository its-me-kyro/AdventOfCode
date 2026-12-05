// 2017 Day 23 Part 2: Coprocessor Conflagration
// Original story: https://adventofcode.com/2017/day/23
// Problem: Find h with a=1.
// Approach: Analyze assembly as counting composites in arithmetic progression; verify constants from input.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs');
const PART = 2;
const code=fs.readFileSync('input.txt','utf8').trim().split(/\r?\n/).filter(s=>s.trim()).map(s=>s.trim().split(/\s+/));
const body=[
  'set f 1','set d 2','set e 2','set g d','mul g e','sub g b','jnz g 2',
  'set f 0','sub e -1','set g e','sub g b','jnz g -8','sub d -1','set g d',
  'sub g b','jnz g -13','jnz f 2','sub h -1','set g b','sub g c','jnz g 2',
  'jnz 1 3','sub b STEP','jnz 1 -23'
];
const isNumber=s=>/^-?\d+$/.test(s);
function optimized(){
  if(code.length!==32||code[30][0]!=='sub'||code[30][1]!=='b'||!isNumber(code[30][2]))return 0n;
  const step=-BigInt(code[30][2]);
  return step>0n&&body.every((s,i)=>code[i+8].join(' ')===s.replace('STEP',code[30][2]))?step:0n;
}
function composite(n){for(let d=2n;d*d<=n;d++)if(n%d===0n)return true;return false;}
const registers=new Map([['a',PART===2?1n:0n]]);
const val=x=>isNumber(x)?BigInt(x):(registers.get(x)??0n);
let pc=0n,mul=0n;
const step=PART===2?optimized():0n;
while(pc>=0n&&pc<BigInt(code.length)){
  if(pc===8n&&step&&val('b')>=3n&&val('c')>=val('b')&&(val('c')-val('b'))%step===0n){
    let h=val('h');
    for(let b=val('b');b<=val('c');b+=step)if(composite(b))h++;
    registers.set('h',h);break;
  }
  const [op,x,y]=code[Number(pc)];
  if(op==='set')registers.set(x,val(y));
  else if(op==='sub')registers.set(x,val(x)-val(y));
  else if(op==='mul'){registers.set(x,val(x)*val(y));mul++;}
  else if(op==='jnz'){if(val(x)!==0n){pc+=val(y);continue;}}
  else throw new Error('unknown instruction');
  pc++;
}
console.log(String(PART===1?mul:val('h')));
