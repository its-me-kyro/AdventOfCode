// 2016 Day 24 Part 1: Air Duct Spelunking
// Original story: https://adventofcode.com/2016/day/24
// Problem: Find shortest tour visiting all numbered points from zero.
// Approach: BFS pairwise grid distances then subset DP or permutations.
// Provenance: New AI-authored implementation; see validation notes
// Version: 26.5.1

const fs=require("node:fs");
const grid=fs.readFileSync("input.txt","utf8").trimEnd().split(/\r?\n/);
const markers=new Map();
for(let y=0;y<grid.length;y++) for(let x=0;x<grid[y].length;x++)
  if(/[0-9]/.test(grid[y][x])) markers.set(Number(grid[y][x]),[x,y]);
const places=[...markers].sort((a,b)=>a[0]-b[0]).map(x=>x[1]), n=places.length;
const key=(x,y)=>`${x},${y}`;
function distances(start) {
  const seen=new Map([[key(...start),0]]), q=[start];
  for(let head=0;head<q.length;head++) {
    const [x,y]=q[head], d=seen.get(key(x,y));
    for(const [a,b] of [[x-1,y],[x+1,y],[x,y-1],[x,y+1]]) {
      const k=key(a,b), c=grid[b]?.[a];
      if(c!==undefined&&c!=="#"&&!seen.has(k)) {seen.set(k,d+1);q.push([a,b]);}
    }
  }
  return places.map(p=>seen.get(key(...p))??Infinity);
}
const dist=places.map(distances), full=(1<<n)-1;
const dp=Array.from({length:full+1},()=>Array(n).fill(Infinity));
dp[1][0]=0;
for(let mask=1;mask<=full;mask++) for(let i=0;i<n;i++) {
  if(!Number.isFinite(dp[mask][i])) continue;
  for(let j=0;j<n;j++) if(!(mask&(1<<j))) {
    const next=mask|(1<<j);
    dp[next][j]=Math.min(dp[next][j],dp[mask][i]+dist[i][j]);
  }
}
const answer=Math.min(...dp[full].map((d,i)=>d+(false?dist[i][0]:0)));
console.log(Number.isFinite(answer)?answer:-1);
