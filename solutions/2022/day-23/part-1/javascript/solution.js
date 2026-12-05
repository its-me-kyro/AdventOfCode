// 2022 Day 23 Part 1: Unstable Diffusion
// Original story: https://adventofcode.com/2022/day/23
// Problem: Count empty ground after ten rounds of elf moves.
// Approach: Propose moves by rotating direction priorities, cancel contested targets, update simultaneously.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART=1;
const fs=require('node:fs'), key=(r,c)=>r+','+c;
let elves=new Map();
fs.readFileSync('input.txt','utf8').trimEnd().split(/\r?\n/).forEach((row,r)=>[...row].forEach((ch,c)=>{if(ch==='#')elves.set(key(r,c),[r,c]);}));
if(!elves.size)throw Error('no elves');
const g=[[[-1,0],[-1,-1],[-1,1]],[[1,0],[1,-1],[1,1]],[[0,-1],[-1,-1],[1,-1]],[[0,1],[-1,1],[1,1]]];
const near=[];for(let r=-1;r<=1;r++)for(let c=-1;c<=1;c++)if(r||c)near.push([r,c]);
let rounds=0;
while(PART===2||rounds<10){
 const p=[], count=new Map();
 for(const [old,[r,c]] of elves){
  if(!near.some(([a,b])=>elves.has(key(r+a,c+b))))continue;
  for(let k=0;k<4;k++){const group=g[(rounds+k)%4];
   if(group.every(([a,b])=>!elves.has(key(r+a,c+b)))){const [a,b]=group[0],v=[r+a,c+b],nk=key(...v);p.push([old,nk,v]);count.set(nk,(count.get(nk)||0)+1);break;}
  }
 }
 let moved=0;for(const [old,nk,v] of p)if(count.get(nk)===1){elves.delete(old);elves.set(nk,v);moved++;}
 rounds++;if(PART===2&&!moved)break;
}
if(PART===2)console.log(rounds);else{let a=Infinity,b=-Infinity,c=Infinity,d=-Infinity;for(const [r,x] of elves.values()){a=Math.min(a,r);b=Math.max(b,r);c=Math.min(c,x);d=Math.max(d,x);}console.log((b-a+1)*(d-c+1)-elves.size);}
