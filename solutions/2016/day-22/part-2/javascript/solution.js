// 2016 Day 22 Part 2: Grid Computing
// Original story: https://adventofcode.com/2016/day/22
// Problem: Move goal data to origin.
// Approach: Search empty-node/goal positions when capacity invariants justify reduction; otherwise track full storage states.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs = require("node:fs");
const nodes = [...fs.readFileSync("input.txt", "utf8").matchAll(
  /node-x(\d+)-y(\d+)\s+(\d+)T\s+(\d+)T\s+(\d+)T/g)].map(m => m.slice(1).map(Number));
const cap = nodes.map(n=>n[2]), used=nodes.map(n=>n[3]), avail=nodes.map(n=>n[4]);

function viable() {
  let count=0;
  for(let i=0;i<nodes.length;i++) if(used[i])
    for(let j=0;j<nodes.length;j++) if(i!==j && used[i]<=avail[j]) count++;
  return count;
}

function minimumMoves() {
  const pos=new Map(nodes.map(([x,y],i)=>[`${x},${y}`,i])), n=nodes.length;
  const origin=pos.get("0,0"), goal=pos.get(`${Math.max(...nodes.filter(([,y])=>y===0).map(([x])=>x))},0`);
  const nbr=nodes.map(([x,y])=>[[x-1,y],[x+1,y],[x,y-1],[x,y+1]]
    .map(([a,b])=>pos.get(`${a},${b}`)).filter(i=>i!==undefined));
  if(goal===origin) return 0;
  const zeros=used.map((u,i)=>u===0?i:-1).filter(i=>i>=0);
  if(zeros.length===1) {
    const hole=zeros[0], mobile=used.map(u=>u<=cap[hole]);
    const loads=used.filter((u,i)=>mobile[i]&&u>0).sort((a,b)=>a-b);
    const spaces=cap.filter((_,i)=>mobile[i]);
    let safe=mobile[origin] && mobile[goal] && loads.length>0
      && loads.at(-1)<=Math.min(...spaces) && (loads.length<2 || loads[0]+loads[1]>Math.max(...spaces));
    // Exchanges with fixed walls and merges between mobile nodes must be impossible.
    if(safe) for(let i=0;i<n;i++) if(!mobile[i]) for(const j of nbr[i]) {
      if(mobile[j] ? used[i]<=cap[j] || loads[0]<=avail[i] : used[i]<=avail[j]) safe=false;
    }
    if(safe) {
      const start=hole*n+goal, seen=new Uint8Array(n*n); seen[start]=1;
      const q=[start]; let dist=0;
      for(let head=0;head<q.length;dist++) {
        const end=q.length;
        for(;head<end;head++) {
          const state=q[head], h=Math.floor(state/n), g=state%n;
          if(g===origin) return dist;
          for(const j of nbr[h]) {
            const step=j*n+(j===g?h:g);
            if(mobile[j]&&!seen[step]) { seen[step]=1; q.push(step); }
          }
        }
      }
      return -1;
    }
  }
  const key=(a,g)=>`${g}|${a.join(",")}`, seen=new Set([key(used,goal)]), q=[[used,goal,0]];
  for(let head=0;head<q.length;head++) {
    const [amounts,g,d]=q[head];
    if(g===origin) return d;
    for(let i=0;i<n;i++) if(amounts[i]) for(const j of nbr[i]) {
      if(amounts[i]>cap[j]-amounts[j]) continue;
      const next=amounts.slice(), ng=g===i?j:g;
      next[j]+=next[i]; next[i]=0;
      const k=key(next,ng);
      if(!seen.has(k)) { seen.add(k); q.push([next,ng,d+1]); }
    }
  }
  return -1;
}
console.log(minimumMoves());
