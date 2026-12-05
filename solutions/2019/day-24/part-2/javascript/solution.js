// 2019 Day 24 Part 2: Planet of Discord
// Original story: https://adventofcode.com/2019/day/24
// Problem: Count bugs after 200 recursive minutes.
// Approach: Maintain sparse depth-indexed grids with cross-level adjacency and excluded center.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
'use strict';
const fs=require('node:fs');
let minutes=200;
if(process.argv.length!==2){
 if(process.argv.length!==4||process.argv[2]!=='--minutes'||!/^\d+$/.test(process.argv[3]))throw Error('expected --minutes N');
 minutes=Number(process.argv[3]);if(!Number.isSafeInteger(minutes))throw Error('minutes out of range');
}
const rows=fs.readFileSync('input.txt','utf8').trim().split(/\r?\n/);
if(rows.length!==5||rows.some(s=>!/^\#[.#?]{4}$|^[.#?]{5}$/.test(s)))throw Error('expected 5x5 bug grid');
const ds=[[-1,0],[1,0],[0,-1],[0,1]];
const initial=[];
for(let y=0;y<5;y++)for(let x=0;x<5;x++)if(rows[y][x]==='#')initial.push([0,y,x]);
function nextFlat(mask){
 let out=0;
 for(let y=0;y<5;y++)for(let x=0;x<5;x++){
  const p=1<<(5*y+x);
  let n=0;
  for(const [dy,dx] of ds){
   const a=y+dy,b=x+dx;
   if(a>=0&&a<5&&b>=0&&b<5&&mask&(1<<(5*a+b)))n++;
  }
  if(n===1||(n===2&&!(mask&p)))out|=p;
 }
 return out;
}
function* adjacent(z,y,x){
 for(const [dy,dx] of ds){
  const a=y+dy,b=x+dx;
  if(a<0||a===5||b<0||b===5)yield [z-1,2+dy,2+dx];
  else if(a===2&&b===2){
   for(let j=0;j<5;j++)yield dy?[z+1,dy===1?0:4,j]:[z+1,j,dx===1?0:4];
  }else yield [z,a,b];
 }
}
if(PART===1){
 let mask=initial.reduce((m,[,y,x])=>m|(1<<(5*y+x)),0),seen=new Set();
 while(!seen.has(mask)){seen.add(mask);mask=nextFlat(mask);}
 console.log(mask);
}else{
 let bugs=new Set(initial.filter(([,y,x])=>y!==2||x!==2).map(s=>s.join(',')));
 for(let i=0;i<minutes;i++){
  const counts=new Map();
  for(const loc of bugs){
   for(const neighbor of adjacent(...loc.split(',').map(Number))){
    const key=neighbor.join(',');
    counts.set(key,(counts.get(key)||0)+1);
   }
  }
  const next=new Set();
  for(const [loc,n] of counts)if(n===1||(n===2&&!bugs.has(loc)))next.add(loc);
  bugs=next;
 }
 console.log(bugs.size);
}
