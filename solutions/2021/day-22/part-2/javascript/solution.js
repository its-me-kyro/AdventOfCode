// 2021 Day 22 Part 2: Reactor Reboot
// Original story: https://adventofcode.com/2021/day/22
// Problem: Count active volume for full coordinates.
// Approach: Subtract intersections by splitting each existing cuboid into disjoint slabs; add new on cuboids and sum inclusive volumes.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

'use strict';
const fs=require('node:fs');
const PART = 2;
function subtract(box, cutter) {
  const overlap=box.map(([a,b],i)=>[a>cutter[i][0]?a:cutter[i][0],b<cutter[i][1]?b:cutter[i][1]]);
  if(overlap.some(([a,b])=>a>b)) return [box];
  const middle=box.slice(),pieces=[];
  for(let i=0;i<3;++i) {
    const [lo,hi]=middle[i],[a,b]=overlap[i];
    if(lo<a) {const piece=middle.slice();piece[i]=[lo,a-1n];pieces.push(piece);}
    if(b<hi) {const piece=middle.slice();piece[i]=[b+1n,hi];pieces.push(piece);}
    middle[i]=[a,b];
  }
  return pieces;
}
let on=[];
for(const line of fs.readFileSync('input.txt','utf8').trim().split(/\r?\n/)) {
  if(!line.trim()) continue;
  const m=/^(on|off) x=(-?\d+)\.\.(-?\d+),y=(-?\d+)\.\.(-?\d+),z=(-?\d+)\.\.(-?\d+)$/.exec(line.trim());
  if(!m) throw Error('invalid reactor instruction');
  const values=m.slice(2).map(BigInt);
  let box=[0,2,4].map(i=>[values[i],values[i+1]]);
  if(box.some(([a,b])=>a>b)) throw Error('reversed interval');
  if(PART===1) {
    box=box.map(([a,b])=>[a > -50n ? a : -50n,b < 50n ? b : 50n]);
    if(box.some(([a,b])=>a>b)) continue;
  }
  on=on.flatMap(current=>subtract(current,box));
  if(m[1]==='on')on.push(box);
}
const total=on.reduce((sum,box)=>sum+box.reduce((v,[a,b])=>v*(b-a+1n),1n),0n);
console.log(total.toString());
