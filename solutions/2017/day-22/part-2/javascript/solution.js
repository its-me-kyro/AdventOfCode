// 2017 Day 22 Part 2: Sporifica Virus
// Original story: https://adventofcode.com/2017/day/22
// Problem: Use four node states for 10 million bursts.
// Approach: Cycle clean/weakened/infected/flagged with state-specific turn and count transitions to infected.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs');
const PART = 2;
const args=process.argv.slice(2);
const bursts=args.length===0?(PART===1?10000:10000000):(args.length===2&&args[0]==='--bursts'?Number(args[1]):-1);
if(!Number.isSafeInteger(bursts)||bursts<0)throw new Error('invalid bursts');
const g=fs.readFileSync('input.txt','utf8').trim().split(/\r?\n/);
const stride=2*(bursts+g[0].length)+1;
if(!Number.isSafeInteger(stride*(bursts+g.length+1)))throw new Error('grid extent too large');
const cells=new Map();
for(let y=0;y<g.length;y++)for(let x=0;x<g[y].length;x++)if(g[y][x]==='#')cells.set((y-Math.floor(g.length/2))*stride+x-Math.floor(g[y].length/2),2);
const turn=[3,0,1,2],next=PART===1?[2,0,0,0]:[1,2,3,0],velocity=[-stride,1,stride,-1];
let pos=0,heading=0,total=0;
for(let i=0;i<bursts;i++){
  const state=cells.get(pos)||0;
  heading=(heading+turn[state])&3;
  const value=next[state];
  if(value){cells.set(pos,value);if(value===2)total++;}
  else cells.delete(pos);
  pos+=velocity[heading];
}
console.log(total);
