// 2022 Day 16 Part 1: Proboscidea Volcanium
// Original story: https://adventofcode.com/2022/day/16
// Problem: Maximize pressure released in 30 minutes.
// Approach: Compute shortest paths between useful valves and use bitmask DP over time/location/opened valves.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require('node:fs');
const graph=new Map(), rates=new Map();
for(const line of fs.readFileSync('input.txt','utf8').split(/\r?\n/).filter(s=>s.trim())) {
  const [src,...dest]=line.match(/[A-Z]{2}/g);
  graph.set(src,dest);
  rates.set(src,Number(line.match(/\d+/)[0]));
}
const active=[...rates.keys()].filter(k=>rates.get(k)>0), n=active.length;
if(n>22) throw Error('too many openable valves for the puzzle-sized subset table');
const distances=new Map();
for(const src of new Set([...active,'AA'])) {
  const d=new Map([[src,0]]), q=[src];
  for(let i=0;i<q.length;i++)
    for(const u of graph.get(q[i])) if(!d.has(u)) {d.set(u,d.get(q[i])+1);q.push(u);}
  distances.set(src,active.map(u=>d.get(u)??Infinity));
}
const best=new Float64Array(2**n), seen=new Map();
function visit(v,time,mask,score) {
  const k=v+':'+time+':'+mask;
  if((seen.get(k)??-1)>=score) return;
  seen.set(k,score);
  best[mask]=Math.max(best[mask],score);
  const ds=distances.get(v);
  for(let i=0;i<n;i++) {
    const t=time-1-ds[i], bit=1<<i;
    if(t>0 && !(mask&bit)) visit(active[i],t,mask|bit,score+t*rates.get(active[i]));
  }
}
visit('AA',1===1?30:26,0,0);
let answer=0;
if(1===1) for(const value of best) answer=Math.max(answer,value);
else {
  const subset=best.slice(), full=best.length-1;
  for(let i=0;i<n;i++)
    for(let mask=0;mask<=full;mask++) if(mask&(1<<i))
      subset[mask]=Math.max(subset[mask],subset[mask^(1<<i)]);
  for(let m=0;m<=full;m++) answer=Math.max(answer,best[m]+subset[full^m]);
}
console.log(answer);
