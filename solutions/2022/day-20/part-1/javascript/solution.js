// 2022 Day 20 Part 1: Grove Positioning System
// Original story: https://adventofcode.com/2022/day/20
// Problem: Mix list then sum coordinates after zero.
// Approach: Track original item identities and move each by value modulo n-1.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART=1;
const fs=require('node:fs');
const values=fs.readFileSync('input.txt','utf8').trim().split(/\s+/).map(x=>BigInt(x)*(PART===1?1n:811589153n));
const n=values.length, m=BigInt(n-1);
if(n<2||values.filter(x=>x===0n).length!==1)throw Error('need at least two values and one zero');
const order=values.map((_,i)=>i);
for(let k=0;k<(PART===1?1:10);k++)for(let i=0;i<n;i++){
 const p=order.indexOf(i);order.splice(p,1);
 let j=(BigInt(p)+values[i])%m;if(j<0n)j+=m;
 order.splice(Number(j),0,i);
}
let z=order.indexOf(values.indexOf(0n));
console.log([1000,2000,3000].reduce((a,v)=>a+values[order[(z+v)%n]],0n).toString());
