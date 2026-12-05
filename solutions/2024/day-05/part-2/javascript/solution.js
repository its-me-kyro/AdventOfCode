// 2024 Day 5 Part 2: Print Queue
// Original story: https://adventofcode.com/2024/day/5
// Problem: Fix invalid updates and sum their middle pages.
// Approach: Topologically sort induced precedence DAG for each invalid update.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const PART = 2;
const [a,b]=require('node:fs').readFileSync('input.txt','utf8').trim().split(/\r?\n\r?\n/);
const rules=[...new Set(a.split(/\r?\n/))].map(line=>line.split('|').map(BigInt));
let answer=0n;
for(const line of b.split(/\r?\n/)){
 const order=line.split(',').map(BigInt),pos=new Map(order.map((v,i)=>[v,i]));
 if(pos.size!==order.length)throw new Error('duplicate print page');
 const edges=rules.filter(([u,v])=>pos.has(u)&&pos.has(v));
 if(edges.every(([u,v])=>pos.get(u)<pos.get(v))){
  if(PART===1)answer+=order[Math.floor(order.length/2)];
 }else if(PART===2){
  const followers=order.map(()=>[]),indegree=order.map(()=>0),fixed=[];
  for(const [u,v] of edges){followers[pos.get(u)].push(pos.get(v));indegree[pos.get(v)]++;}
  while(fixed.length<order.length){
   const i=indegree.indexOf(0);
   if(i<0)throw new Error('cyclic rules for this update');
   indegree[i]=-1;fixed.push(order[i]);
   for(const j of followers[i])indegree[j]--;
  }
  answer+=fixed[Math.floor(fixed.length/2)];
 }
}
console.log(answer.toString());
