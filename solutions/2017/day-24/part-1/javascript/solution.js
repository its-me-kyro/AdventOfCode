// 2017 Day 24 Part 1: Electromagnetic Moat
// Original story: https://adventofcode.com/2017/day/24
// Problem: Find strongest bridge from port zero.
// Approach: DFS unused indexed components matching open port, accumulating strength.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs');
const PART = 1;
const pieces=fs.readFileSync('input.txt','utf8').trim().split(/\r?\n/).filter(Boolean).map(row=>row.split('/').map(BigInt));
const byPort=new Map();
function add(a,b,i){if(!byPort.has(a))byPort.set(a,[]);byPort.get(a).push([b,1n<<BigInt(i)]);}
pieces.forEach(([a,b],i)=>{add(a,b,i);if(a!==b)add(b,a,i);});
const memo=new Map();
function search(port,used){
  const key=port+':'+used;
  if(memo.has(key))return memo.get(key);
  let strength=0n,longest=0,weighted=0n;
  const equivalent=new Set();
  for(const [other,bit] of byPort.get(port)||[]){
    if(used&bit||equivalent.has(other))continue;
    equivalent.add(other);
    const [s,len,w]=search(other,used|bit),cost=port+other;
    if(s+cost>strength)strength=s+cost;
    if(len+1>longest||(len+1===longest&&w+cost>weighted)){longest=len+1;weighted=w+cost;}
  }
  const result=[strength,longest,weighted];
  memo.set(key,result);
  return result;
}
const [s,,w]=search(0n,0n);
console.log(String(PART===1?s:w));
