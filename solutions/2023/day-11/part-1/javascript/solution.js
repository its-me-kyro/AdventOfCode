// 2023 Day 11 Part 1: Cosmic Expansion
// Original story: https://adventofcode.com/2023/day/11
// Problem: Sum pairwise distances after empty rows/cols expand.
// Approach: Transform coordinates by prefix count of empty rows/columns, sum Manhattan distances.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const PART=1;
let factor=PART===1?2n:1000000n;
if(process.argv.length>2){
  if(process.argv.length!==4||process.argv[2]!=='--factor')throw Error('expected --factor N');
  factor=BigInt(process.argv[3]);
}
if(factor<1n)throw Error('positive expansion factor required');
const g=require('node:fs').readFileSync('input.txt','utf8').trimEnd().split(/\r?\n/);
const ys=[],xs=[];
g.forEach((row,y)=>Array.from(row).forEach((c,x)=>{if(c==='#'){ys.push(y);xs.push(x);}}));
function distance(c){
  c.sort((a,b)=>a-b);
  let last=-1,rank=-1,prefix=0n,total=0n;
  for(let i=0;i<c.length;i++){
    const val=c[i];
    if(val!==last){last=val;rank++;}
    const n=BigInt(val)+(factor-1n)*BigInt(val-rank);
    total+=BigInt(i)*n-prefix; prefix+=n;
  }
  return total;
}
console.log(String(distance(ys)+distance(xs)));
