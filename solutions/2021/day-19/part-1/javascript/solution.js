// 2021 Day 19 Part 1: Beacon Scanner
// Original story: https://adventofcode.com/2021/day/19
// Problem: Count unique beacons after aligning scanners.
// Approach: Try 24 proper rotations, vote on translation for overlapping beacon pairs, accept 12 matches and merge.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('fs');
const PART=1;
const scanners=[];
for(const s of fs.readFileSync('input.txt','utf8').trim().split(/\r?\n/)){
  if(s.startsWith('--- scanner '))scanners.push([]);
  else if(s.trim()){
    const v=s.split(',').map(Number);
    if(v.length!==3||!v.every(n=>Number.isSafeInteger(n)&&Math.abs(n)<=1e12))throw Error('Invalid 3D coordinate');
    scanners.at(-1).push(v);
  }
}
function key(a){return a.join(',');}
if(!scanners.length||scanners.some(points=>!points.length||new Set(points.map(key)).size!==points.length))
  throw Error('Empty scanner or duplicate local reading');
const rots=[];
for(let i=0;i<3;i++)for(let j=0;j<3;j++)if(j!==i){
  const p=[i,j,3-i-j], parity=(Number(i>j)+Number(i>p[2])+Number(j>p[2]))%2?-1:1;
  for(const x of [1,-1])for(const y of [1,-1])rots.push([p,[x,y,parity*x*y]]);
}
function match(a,b){
  for(const [p,s] of rots){
    const rb=b.map(v=>p.map((k,i)=>v[k]*s[i])), hits=new Map();
    for(const x of a)for(const y of rb){
      const delta=x.map((v,i)=>v-y[i]),k=key(delta);
      const count=(hits.get(k)||0)+1;
      if(count>=12)return [rb.map(v=>v.map((x,i)=>x+delta[i])),delta];
      hits.set(k,count);
    }
  }
  return null;
}
const queue=[0], world=[scanners[0]], origins=[[0,0,0]],todo=new Set(scanners.keys());
todo.delete(0);
for(let k=0;k<queue.length;k++){
  for(const j of todo){
    const result=match(world[queue[k]],scanners[j]);
    if(result){
      [world[j],origins[j]]=result;
      todo.delete(j);queue.push(j);
    }
  }
}
if(todo.size)throw Error('Disconnected scanner overlap graph');
if(PART===1)console.log(new Set(world.flat().map(key)).size);
else{
  let best=0;
  for(const a of origins)for(const b of origins)best=Math.max(best,a.reduce((v,x,i)=>v+Math.abs(x-b[i]),0));
  console.log(best);
}
