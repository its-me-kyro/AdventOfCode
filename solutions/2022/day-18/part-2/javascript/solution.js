// 2022 Day 18 Part 2: Boiling Boulders
// Original story: https://adventofcode.com/2022/day/18
// Problem: Count only exterior surface.
// Approach: Flood-fill air in padded bounding box and count faces adjacent to reachable air.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs');
const key=p=>p.join(',');
const cubes=new Map();
for(const line of fs.readFileSync('input.txt','utf8').split(/\r?\n/).filter(s=>s.trim())) {
  const p=line.split(',').map(Number);
  cubes.set(key(p),p);
}
const adj=p=>[0,1,2].flatMap(i=>[-1,1].map(d=>p.map((x,j)=>i===j?x+d:x)));
let area=0;
if(2===1) {
  for(const p of cubes.values())for(const q of adj(p))if(!cubes.has(key(q)))area++;
} else if(cubes.size) {
  let lower=[Infinity,Infinity,Infinity], upper=[-Infinity,-Infinity,-Infinity];
  for(const p of cubes.values()) for(let i=0;i<3;i++) {
    lower[i]=Math.min(lower[i],p[i]-1);
    upper[i]=Math.max(upper[i],p[i]+1);
  }
  const q=[lower],seen=new Set([key(lower)]);
  for(let i=0;i<q.length;i++) for(const v of adj(q[i])) {
    const k=key(v);
    if(cubes.has(k)) area++;
    else if(!seen.has(k)&&v.every((x,i)=>lower[i]<=x&&x<=upper[i])) {
      seen.add(k);q.push(v);
    }
  }
}
console.log(area);
