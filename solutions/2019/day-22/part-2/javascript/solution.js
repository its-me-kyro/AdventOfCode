// 2019 Day 22 Part 2: Slam Shuffle
// Original story: https://adventofcode.com/2019/day/22
// Problem: Find card at position 2020 after many shuffles.
// Approach: Exponentiate affine transform via binary composition and invert modulo large prime.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
'use strict';
const fs=require('node:fs');
const opt={size:PART===1?10007n:119315717514047n,rounds:PART===1?1n:101741582076661n,query:PART===1?2019n:2020n};
for(let i=2;i<process.argv.length;i+=2){
  const key=process.argv[i].slice(2);
  if(!process.argv[i].startsWith('--')||!Object.hasOwn(opt,key)||i+1>=process.argv.length)throw Error('unknown or missing argument');
  opt[key]=BigInt(process.argv[i+1]);
}
const {size:n,rounds,query:q}=opt;
if(n<2n||rounds<0n||q<0n||q>=n)throw Error('invalid parameters');
const mod=x=>(x%n+n)%n;
const combine=([a,b],[c,d])=>[mod(a*c),mod(a*d+b)];
function power(f,k){
 let o=[1n,0n];
 while(k){if(k&1n)o=combine(f,o);f=combine(f,f);k>>=1n;}
 return o;
}
function inverse(a){
 let b=n,x=1n,y=0n;
 while(b){const h=a/b;[a,b]=[b,a%b];[x,y]=[y,x-h*y];}
 if(a!==1n)throw Error('not invertible');
 return mod(x);
}
let f=[1n,0n];
for(let line of fs.readFileSync('input.txt','utf8').split(/\r?\n/)){
 line=line.trim();
 if(!line)continue;
 let g;
 if(line==='deal into new stack')g=[-1n,-1n];
 else if(line.startsWith('cut '))g=[1n,-BigInt(line.slice(4))];
 else if(line.startsWith('deal with increment '))g=[BigInt(line.slice(20)),0n];
 else throw Error('unrecognized shuffle');
 f=combine(g,f);
}
let [m,b]=power(f,rounds);
console.log((PART===1?mod(m*q+b):mod((q-b)*inverse(m))).toString());
